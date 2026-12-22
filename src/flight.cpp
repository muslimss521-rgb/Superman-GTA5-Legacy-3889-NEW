// Полёт, взлёт/прыжок по пробелу, приземление с ударной волной, суперскорость,
// пассивные способности и защита от парашюта.

#include "common.h"

bool g_flying     = false;
bool g_supersonic = false;

static bool  g_diving   = false;  // пике (B в полёте)
static bool  g_dropping = false;  // своё падение вместо скайдайва
static bool  g_landing  = false;  // управляемое приземление по Ctrl
static bool  g_fastLanding = false; // скоростное приземление W+Shift+Ctrl
static V3    g_vel      = { 0, 0, 0 };
static float g_roll     = 0.0f;
static float g_heading  = 0.0f; // сглаженный курс корпуса, отдельно от направления камеры
static float g_turnDelta = 0.0f; // полный угол запроса поворота для расчёта крена
static DWORD g_flyStart = 0;
static DWORD g_lastCrash = 0;

enum FlightAnim { ANIM_NONE, ANIM_FLY, ANIM_HOVER, ANIM_SUPER, ANIM_DROP };
static int g_curAnim = ANIM_NONE;
static DWORD g_animStartedAt = 0;
static bool g_animFrozen = false;

float FlightSpeed() { return Len(g_vel); }

float TimeComp()
{
    if (g_bulletTime && cfg.btPlayerNormal && cfg.btScale > 0.01f)
        return (1.0f / cfg.btScale) * cfg.btRateBoost;
    return 1.0f;
}

// ---------------------------------------------------------------------------
// Анимации полёта
// ---------------------------------------------------------------------------

static void AnimFor(int which, const std::string*& dict, const std::string*& name)
{
    switch (which)
    {
    case ANIM_FLY:   dict = &cfg.flyDict;        name = &cfg.flyAnim;        break;
    case ANIM_SUPER: dict = &cfg.supersonicDict; name = &cfg.supersonicAnim; break;
    case ANIM_DROP:  dict = &cfg.dropDict;       name = &cfg.dropAnim;       break;
    default:         dict = &cfg.hoverDict;      name = &cfg.hoverAnim;      break;
    }
}

static void PlayFlightAnim(Ped ped, int which)
{
    const std::string *dict, *name;
    AnimFor(which, dict, name);

    static int   missing = 0;
    static DWORD lastReset = 0;
    if (g_curAnim == which)
    {
        if (ENTITY::IS_ENTITY_PLAYING_ANIM(ped, S(*dict), S(*name), 3))
        {
            missing = 0;
            // Boost и Superboost удерживают кадр, соответствующий 1,0 секунде.
            if (!g_animFrozen && (which == ANIM_FLY || which == ANIM_SUPER) && Now() - g_animStartedAt >= 1000)
            {
                float duration = ENTITY::_GET_ANIM_DURATION(S(*dict), S(*name));
                if (duration > 0.001f)
                {
                    float frameAtOneSecond = Clamp(1.0f / duration, 0.0f, 1.0f);
                    ENTITY::SET_ENTITY_ANIM_CURRENT_TIME(ped, S(*dict), S(*name), frameAtOneSecond);
                    ENTITY::SET_ENTITY_ANIM_SPEED(ped, S(*dict), S(*name), 0.0f);
                    g_animFrozen = true;
                }
            }
            return;
        }
        if (++missing < 15) return;
        missing = 0;
        if (Now() - lastReset > 1000)
        {
            AI::CLEAR_PED_TASKS_IMMEDIATELY(ped);
            lastReset = Now();
        }
    }
    if (!EnsureAnimDict(*dict)) return;
    // Flight animations are visual only: never lock the ped's world position/axes.
    // Movement is driven by SET_ENTITY_VELOCITY in UpdateFlight().
    BOOL lock = FALSE;
    AI::TASK_PLAY_ANIM(ped, S(*dict), S(*name), 8.0f, -8.0f, -1, cfg.animFlags, 0.0f, lock, lock, lock);
    g_curAnim = which;
    g_animStartedAt = Now();
    g_animFrozen = false;
}

static void StopFlightAnims(Ped ped)
{
    for (int w = ANIM_FLY; w <= ANIM_DROP; ++w)
    {
        const std::string *dict, *name;
        AnimFor(w, dict, name);
        AI::STOP_ANIM_TASK(ped, S(*dict), S(*name), -8.0f);
    }
}

static void FixHead(Ped ped, V3 dir)
{
    if (!cfg.headFix) return;
    static DWORD last = 0;
    if (Now() - last < 250) return;
    last = Now();
    dir.z = Clamp(dir.z, -0.5f, 0.5f);
    V3 head   = ToV3(PED::GET_PED_BONE_COORDS(ped, 31086, 0.0f, 0.0f, 0.0f));
    V3 target = head + Norm(dir) * 15.0f;
    PED::SET_PED_CAN_HEAD_IK(ped, TRUE);
    AI::TASK_LOOK_AT_COORD(ped, target.x, target.y, target.z, 1000.0f, 0, 3);
}

// ---------------------------------------------------------------------------
// Пассивные способности и защита от парашюта
// ---------------------------------------------------------------------------

// Объявление нужно здесь, чтобы блокировать не только известные клипы,
// но и сам активный parachute/free-fall task GTA.
static bool InParachuteState(Ped ped);
static bool g_parachuteTaskWasActive = false;

// GTA может запускать несколько вариантов skydiving-анимаций в разных dict.
// STOP_ANIM_TASK ниже — дополнительная очистка; основной барьер — сброс
// штатной задачи, пока native сообщает о parachute/free-fall состоянии.
static void StopGTAParachuteAnims(Ped ped)
{
    AI::STOP_ANIM_TASK(ped, S("skydive@base"), S("free_fall"), -8.0f);
    AI::STOP_ANIM_TASK(ped, S("skydive@chute"), S("chute_idle"), -8.0f);
    AI::STOP_ANIM_TASK(ped, S("skydive@parachute@"), S("chute_idle"), -8.0f);
}

// Выполняется каждый игровой кадр: GTA не должна повторно выдавать предмет,
// запускать раскрытие или принимать стандартные команды парашюта.
static void EnforceNoParachute(Ped ped, Player pl)
{
    if (!cfg.disableParachute) return;

    // Критическое исправление: GTA может воспроизводить парашютную анимацию
    // как штатную задачу, которую STOP_ANIM_TASK с одним dict не перехватывает.
    // Пока native сообщает о парашюте/свободном падении, немедленно очищаем
    // именно штатную задачу каждый кадр; собственное управление полётом
    // продолжает работать через UpdateFlight.
    const bool parachuteTaskActive = InParachuteState(ped);
    // CLEAR_PED_TASKS_IMMEDIATELY вызывается только при входе в штатное
    // состояние парашюта. Повторный сброс каждый кадр уничтожает и наши
    // собственные hover/boost-анимации, поэтому используем edge-trigger.
    if (parachuteTaskActive && !g_parachuteTaskWasActive)
        AI::CLEAR_PED_TASKS_IMMEDIATELY(ped);
    g_parachuteTaskWasActive = parachuteTaskActive;

    // Именованные клипы дополнительно подавляются каждый кадр, но без
    // очистки всего дерева задач, чтобы кастомный полёт продолжал играть.
    StopGTAParachuteAnims(ped);

    WEAPON::REMOVE_WEAPON_FROM_PED(ped, PARACHUTE_HASH);
    PED::SET_PED_COMPONENT_VARIATION(ped, 5, 0, 0, 2);
    PLAYER::SET_AUTO_GIVE_PARACHUTE_WHEN_ENTER_PLANE(pl, FALSE);

    // Стандартные команды раскрытия/отцепления блокируются каждый кадр.
    CONTROLS::DISABLE_CONTROL_ACTION(0, 144, TRUE);
    CONTROLS::DISABLE_CONTROL_ACTION(0, 145, TRUE);
}

void ApplyPassive(Ped ped, Player pl)
{
    if (cfg.invincible)
    {
        PLAYER::SET_PLAYER_INVINCIBLE(pl, TRUE);
        ENTITY::SET_ENTITY_INVINCIBLE(ped, TRUE);
    }
    if (cfg.noRagdoll)
    {
        PED::SET_PED_CAN_RAGDOLL(ped, FALSE);
        PED::SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT(ped, FALSE);
    }
    if (cfg.noWanted)
    {
        PLAYER::CLEAR_PLAYER_WANTED_LEVEL(pl);
        PLAYER::SET_MAX_WANTED_LEVEL(0);
    }
    if (cfg.infiniteStamina) PLAYER::RESTORE_PLAYER_STAMINA(pl, 1.0f);
    PLAYER::SET_PLAYER_MELEE_WEAPON_DAMAGE_MODIFIER(pl, cfg.meleeMultiplier);
    PLAYER::SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER(pl, Clamp(cfg.sprintMultiplier, 1.0f, 1.49f));

    EnforceNoParachute(ped, pl);

    // Пули отскакивают искрами
    if (cfg.bulletSparks && ENTITY::HAS_ENTITY_BEEN_DAMAGED_BY_ANY_PED(ped))
    {
        V3 chest = ToV3(PED::GET_PED_BONE_COORDS(ped, 24818, 0.0f, 0.1f, 0.0f));
        Ptfx(cfg.sparkAsset, cfg.sparkName, chest, cfg.sparkScale);
        Sfx("bullet_deflect", 0.6f);
        ENTITY::CLEAR_ENTITY_LAST_DAMAGE_ENTITY(ped);
    }
}

void RemovePassive(Ped ped, Player pl)
{
    PLAYER::SET_PLAYER_INVINCIBLE(pl, FALSE);
    ENTITY::SET_ENTITY_INVINCIBLE(ped, FALSE);
    PED::SET_PED_CAN_RAGDOLL(ped, TRUE);
    PED::SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT(ped, TRUE);
    PLAYER::SET_PLAYER_MELEE_WEAPON_DAMAGE_MODIFIER(pl, 1.0f);
    PLAYER::SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER(pl, 1.0f);
    PLAYER::SET_MAX_WANTED_LEVEL(5);
    PED::SET_PED_MOVE_RATE_OVERRIDE(ped, 1.0f);
}

static bool InParachuteState(Ped ped)
{
    // GET_PED_PARACHUTE_STATE:
    // -1 = normal, 0 = parachute on back (not deployed),
    // 1 = opening, 2 = open, 3 = falling after parachute.
    // State 0 must NOT trigger CLEAR_PED_TASKS_IMMEDIATELY.
    const int state = PED::GET_PED_PARACHUTE_STATE(ped);
    return state >= 1 || PED::IS_PED_IN_PARACHUTE_FREE_FALL(ped);
}

static bool AboutToSkydive(Ped ped)
{
    if (InParachuteState(ped)) return true;
    if (!ENTITY::IS_ENTITY_IN_AIR(ped)) return false;
    float h  = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped);
    float vz = ToV3(ENTITY::GET_ENTITY_VELOCITY(ped)).z;
    return h > 3.0f && (vz < -1.0f || PED::IS_PED_FALLING(ped));
}

// ---------------------------------------------------------------------------
// Приземление с ударной волной
// ---------------------------------------------------------------------------

void LandingShockwave(Ped ped, float strength)
{
    V3 p = EntityPos(ped);
    p.z -= 1.0f;
    // Взрыв только для вида и звука: урон 0, игрок неуязвим
    Explosion(p, cfg.shockExplosionType, 0.0f, true, false, cfg.shockCameraShake * strength);
    CamShake("LARGE_EXPLOSION_SHAKE", 0.5f * cfg.shockCameraShake * strength);
    float lift = cfg.shockForce > 0 ? cfg.shockLift / cfg.shockForce : 0.4f;
    PushAround(ped, p, cfg.shockRadius * Clamp(strength, 0.5f, 2.5f), cfg.shockForce * strength, { 0, 0, 0 }, lift, 1.0f);
    Sfx("landing_shockwave");
}

// ---------------------------------------------------------------------------
// Взлёт / посадка
// ---------------------------------------------------------------------------

static void StartFlight(Ped ped, bool fromGround)
{
    g_flying     = true;
    g_diving     = false;
    g_dropping   = false;
    g_landing    = false;
    g_fastLanding = false;
    g_supersonic = false;
    g_curAnim    = ANIM_NONE;
    g_flyStart   = Now();
    g_vel        = ToV3(ENTITY::GET_ENTITY_VELOCITY(ped));
    g_roll       = 0.0f;
    g_heading    = CamRot().z;
    g_turnDelta  = 0.0f;

    if (AboutToSkydive(ped)) AI::CLEAR_PED_TASKS_IMMEDIATELY(ped);
    else                     AI::CLEAR_PED_TASKS(ped);
    ENTITY::SET_ENTITY_COLLISION(ped, TRUE, TRUE);
    ENTITY::SET_ENTITY_HAS_GRAVITY(ped, FALSE);
    // Не даём штатному head-IK и look-at задачам разворачивать лицо
    // к игровой камере во время полёта. Ориентацией управляет g_heading.
    PED::SET_PED_CAN_HEAD_IK(ped, FALSE);
    AI::TASK_CLEAR_LOOK_AT(ped);

    if (fromGround)
    {
        g_vel.z = 14.0f;
        Sfx("takeoff");
    }
}

void StopFlight(Ped ped)
{
    if (!g_flying) return;
    if (g_supersonic) PostFxStop(cfg.supersonicPostFx);
    g_flying = g_diving = g_dropping = g_landing = g_fastLanding = g_supersonic = false;
    g_curAnim = ANIM_NONE;
    g_animFrozen = false;
    g_roll = 0.0f;
    g_heading = CamRot().z;
    g_turnDelta = 0.0f;
    SfxLoop("flight_loop", false);
    ENTITY::SET_ENTITY_COLLISION(ped, TRUE, TRUE);
    ENTITY::SET_ENTITY_HAS_GRAVITY(ped, TRUE);
    StopFlightAnims(ped);
    AI::CLEAR_PED_TASKS_IMMEDIATELY(ped);
    AI::TASK_CLEAR_LOOK_AT(ped);
    PED::SET_PED_CAN_HEAD_IK(ped, TRUE);
    ENTITY::SET_ENTITY_ROTATION(ped, 0.0f, 0.0f, CamRot().z, 2, TRUE);
}

// ---------------------------------------------------------------------------
// Полёт
// ---------------------------------------------------------------------------

static void UpdateFlight(Ped ped)
{
    // Single Ctrl starts controlled landing; double-tap Ctrl exits flight immediately.
    static DWORD lastCtrlTap = 0;
    if (InputPressed(cfg.land) || InputPressed(cfg.descend))
    {
        DWORD now = Now();
        if (lastCtrlTap != 0 && now - lastCtrlTap <= 450)
        {
            lastCtrlTap = 0;
            StopFlight(ped);
            return;
        }

        lastCtrlTap = now;
        if (!g_landing)
        {
            // W+Shift+Ctrl requests a direct high-speed landing: keep the current
            // flight speed instead of easing/braking before descent.
            float forwardInput = -CONTROLS::GET_DISABLED_CONTROL_NORMAL(0, 31);
            g_fastLanding = forwardInput > 0.2f && InputDown(cfg.supersonic);
            g_landing = true;
            g_diving = false;
            g_dropping = false;
            if (g_supersonic) PostFxStop(cfg.supersonicPostFx);
            g_supersonic = false;
        }
    }

    EnforceNoParachute(ped, PLAYER::PLAYER_ID());
    static const int disabled[] = { 21, 22, 30, 31, 32, 33, 34, 35, 36, 44 };
    for (int c : disabled) CONTROLS::DISABLE_CONTROL_ACTION(0, c, TRUE);

    float dt = FrameTime();
    V3 camRot = CamRot();
    V3 fwd = CamForward(), right = CamRight();
    // Julio-style steering: корпус не телепортируется за камерой, а плавно
    // доворачивается к её курсу; скорость следует за тем же сглаженным курсом.

    float moveF = -CONTROLS::GET_DISABLED_CONTROL_NORMAL(0, 31);
    float moveR =  CONTROLS::GET_DISABLED_CONTROL_NORMAL(0, 30);
    float moveU = (InputDown(cfg.fly) ? 1.0f : 0.0f) - (InputDown(cfg.descend) ? 1.0f : 0.0f);

    // Exact flight mapping while W is held:
    // W = hover animation / cruise, W+Shift = boost, double-tap Shift = superboost.
    static DWORD lastShiftTap = 0;
    bool wantBoost = InputDown(cfg.supersonic) && moveF > 0.2f && !g_diving && !g_dropping;
    if (wantBoost && InputPressed(cfg.supersonic))
    {
        DWORD now = Now();
        if (lastShiftTap != 0 && now - lastShiftTap <= 500)
        {
            g_supersonic = true;
            lastShiftTap = 0;
            PostFxStart(cfg.supersonicPostFx);
            if (cfg.sonicBoom && Len(g_vel) > cfg.cruiseSpeed * 0.5f)
            {
                Sfx("sonic_boom");
                if (cfg.sonicCameraShake) CamShake("SMALL_EXPLOSION_SHAKE", 0.12f);
            }
        }
        else
        {
            lastShiftTap = now;
            g_supersonic = false;
        }
    }

    bool wantSuper = wantBoost && g_supersonic;
    if (!wantBoost)
    {
        if (g_supersonic) PostFxStop(cfg.supersonicPostFx);
        g_supersonic = false;
    }

    // B в полёте — пике с ударной волной
    if (InputPressed(cfg.groundPound) && CooldownReady(CD_POUND)) { g_diving = true; g_dropping = false; }
    if (g_dropping && (InputPressed(cfg.fly) || moveF > 0.3f)) g_dropping = false;

    float speed = wantSuper ? cfg.supersonicSpeed : (wantBoost ? cfg.boostSpeed : cfg.cruiseSpeed);

    V3 target;
    float k; // доля сближения скорости с целевой за кадр
    if (g_landing)
    {
        // Keep the current flight speed. The W+Shift+Ctrl variant uses a steeper
        // descent angle, but does not reduce the magnitude of the velocity.
        float landingSpeed = Len(g_vel);
        if (landingSpeed < 3.0f) landingSpeed = 3.0f;
        V3 horizontal = Norm(V3{ g_vel.x, g_vel.y, 0.0f });
        if (Len(horizontal) < 0.01f)
            horizontal = { -sinf(Rad(g_heading)), cosf(Rad(g_heading)), 0.0f };
        const float horizontalFactor = g_fastLanding ? 0.5f : 0.70710678f;
        const float verticalFactor = g_fastLanding ? 0.8660254f : 0.70710678f;
        target = horizontal * (landingSpeed * horizontalFactor) +
                 V3{ 0.0f, 0.0f, -landingSpeed * verticalFactor };
        k = 1.0f; // instant velocity change; no gradual slowdown
    }
    else if (g_diving)
    {
        target = { 0.0f, 0.0f, -cfg.diveSpeed * 1.4f };
        k = 1.0f - expf(-6.0f * dt);
    }
    else if (g_dropping)
    {
        target = { g_vel.x * 0.5f, g_vel.y * 0.5f, -cfg.diveSpeed * 0.8f };
        k = 1.0f - expf(-1.2f * dt);
    }
    else
    {
        float desiredYaw = camRot.z;
        float yawDelta = desiredYaw - g_heading;
        while (yawDelta > 180.0f) yawDelta -= 360.0f;
        while (yawDelta < -180.0f) yawDelta += 360.0f;
        g_turnDelta = yawDelta;
        float turnRate = wantSuper ? 2.8f : (wantBoost ? 3.6f : 4.5f);
        float yawStep = Clamp(yawDelta, -turnRate * dt * 60.0f, turnRate * dt * 60.0f);
        g_heading += yawStep;
        while (g_heading > 180.0f) g_heading -= 360.0f;
        while (g_heading < -180.0f) g_heading += 360.0f;
        float yawRad = Rad(g_heading);
        V3 flightForward = { -sinf(yawRad), cosf(yawRad), fwd.z };
        flightForward = Norm(flightForward);
        V3 flightRight = { cosf(yawRad), sinf(yawRad), 0.0f };
        target = flightForward * (moveF * speed) + flightRight * (moveR * speed * 0.7f) + V3{ 0, 0, moveU * cfg.verticalSpeed };
        bool idle = fabsf(moveF) < 0.05f && fabsf(moveR) < 0.05f && fabsf(moveU) < 0.05f;
        // Acceleration и HoverDrag заданы «на кадр при 60 FPS»
        float a = idle ? cfg.hoverDrag : cfg.acceleration;
        k = 1.0f - powf(1.0f - Clamp(a, 0.001f, 0.99f), dt * 60.0f);
    }
    g_vel = g_vel + (target - g_vel) * k;

    float tc = TimeComp();
    // Move the real ped through GTA physics so world collision remains enabled.
    // The old invisible-anchor teleport bypassed collision and could prevent landing.
    ENTITY::SET_ENTITY_COLLISION(ped, TRUE, TRUE);
    ENTITY::SET_ENTITY_VELOCITY(ped, g_vel.x * tc, g_vel.y * tc, g_vel.z * tc);

    // Поворот как в JulioNIB: взгляд задаёт курс, корпус плавно доворачивается,
    // а крен зависит от реального угла поворота, а не только от бокового стика.
    float curSpeed = Len(g_vel);
    bool  moving = !g_landing && !g_diving && !g_dropping && moveF > 0.15f && curSpeed > 4.0f;
    float pitch = 0.0f;
    float bankInput = Clamp(g_turnDelta / 32.0f, -1.0f, 1.0f);
    float rollTarget = moving ? Clamp(-bankInput * cfg.bankAngle - moveR * cfg.bankAngle * 0.35f,
                                      -cfg.bankAngle * 1.35f, cfg.bankAngle * 1.35f) : 0.0f;
    float bankBlend = 1.0f - expf(-(wantSuper ? 3.2f : 5.5f) * dt);
    g_roll += (rollTarget - g_roll) * bankBlend;
    int anim = ANIM_HOVER;
    if (g_landing)       { pitch = 0.0f; anim = ANIM_DROP; }
    else if (g_diving)   { pitch = -80.0f; anim = ANIM_SUPER; }
    else if (g_dropping) { anim = ANIM_DROP; }
    else if (moving)
    {
        pitch = Clamp(camRot.x * cfg.pitchScale, -80.0f, 80.0f);
        anim = wantSuper ? ANIM_SUPER : (wantBoost ? ANIM_FLY : ANIM_HOVER);
    }
    ENTITY::SET_ENTITY_ROTATION(ped, pitch, g_roll, g_heading, 2, TRUE);
    PlayFlightAnim(ped, anim);
    // Не запускаем TASK_LOOK_AT_COORD в полёте: он конфликтует с
    // ориентацией корпуса и заставляет персонажа смотреть на камеру.

    SfxLoop("flight_loop", true, cfg.sndFlight * Clamp(curSpeed / cfg.cruiseSpeed, 0.15f, 1.0f));

    // Сбиваем всех на пути
    if (cfg.knockPedsInFlight && curSpeed > cfg.knockMinSpeed)
        PushAround(ped, EntityPos(ped), cfg.knockRadius, curSpeed * 0.6f, Norm(g_vel), 0.3f, 0.8f);

    // Врезался на сверхзвуке — взрыв
    if (cfg.flyThroughDamage && g_supersonic && curSpeed > cfg.supersonicSpeed * 0.6f &&
        ENTITY::HAS_ENTITY_COLLIDED_WITH_ANYTHING(ped) && Now() - g_lastCrash > 400)
    {
        Explosion(EntityPos(ped) + Norm(g_vel) * 2.0f, 4, 1.0f, true, false, 0.6f);
        g_lastCrash = Now();
    }

    // Complete landing only after Ctrl was pressed and ground contact is reached.
    if (g_landing)
    {
        float height = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped);
        bool onGround = !ENTITY::IS_ENTITY_IN_AIR(ped);
        if (height <= 0.35f && (onGround || g_vel.z > -0.5f))
        {
            float impactSpeed = fabsf(g_vel.z);
            StopFlight(ped);
            if (impactSpeed >= cfg.shockMinSpeed)
                LandingShockwave(ped, Clamp(impactSpeed / cfg.shockMinSpeed, 1.0f, 2.0f));
            return;
        }
    }
}

// ---------------------------------------------------------------------------
// На земле: прыжок/взлёт по пробелу, суперскорость
// ---------------------------------------------------------------------------

static DWORD g_flyPressAt = 0;
static bool  g_flyHeld = false;
static int   g_jumpFrames = 0;
static V3    g_jumpVel;

static void UpdateGround(Ped ped, Player pl)
{
    EnforceNoParachute(ped, pl);
    CONTROLS::DISABLE_CONTROL_ACTION(0, 22, TRUE); // пробел — наш

    // Если GTA уже перевела педа в состояние парашюта, немедленно
    // отменяем её задачу и передаём управление собственному падению.
    // Обычное свободное падение также перехватывается ниже, как и раньше.
    if (cfg.disableParachute && InParachuteState(ped))
    {
        // EnforceNoParachute уже однократно снял штатную задачу.
        StartFlight(ped, false);
        g_dropping = true;
        g_curAnim = ANIM_NONE;
        return;
    }
    if (cfg.disableParachute && AboutToSkydive(ped))
    {
        // Перехватываем обычное падение и передаём его своей физике.
        StartFlight(ped, false);
        g_dropping = true;
        g_curAnim = ANIM_NONE;
        return;
    }

    // Пробел: короткое нажатие — суперпрыжок, удержание — взлёт
    if (InputPressed(cfg.fly)) { g_flyPressAt = Now(); g_flyHeld = true; }
    if (g_flyHeld)
    {
        if (!InputDown(cfg.fly))
        {
            g_flyHeld = false;
            if (Now() - g_flyPressAt < (DWORD)cfg.tapHoldMs && !ENTITY::IS_ENTITY_IN_AIR(ped) && CooldownReady(CD_JUMP))
            {
                V3 f = ToV3(ENTITY::GET_ENTITY_FORWARD_VECTOR(ped));
                bool movingNow = ENTITY::GET_ENTITY_SPEED(ped) > 1.0f;
                g_jumpVel = { movingNow ? f.x * cfg.jumpForward : 0.0f, movingNow ? f.y * cfg.jumpForward : 0.0f, cfg.jumpPower };
                AI::TASK_JUMP(ped, TRUE);
                g_jumpFrames = 6;
                CooldownStart(CD_JUMP);
                Sfx("super_jump");
            }
        }
        else if (Now() - g_flyPressAt >= (DWORD)cfg.tapHoldMs)
        {
            g_flyHeld = false;
            StartFlight(ped, !ENTITY::IS_ENTITY_IN_AIR(ped));
            return;
        }
    }
    if (g_jumpFrames > 0)
    {
        --g_jumpFrames;
        float tc = TimeComp();
        ENTITY::SET_ENTITY_VELOCITY(ped, g_jumpVel.x * tc, g_jumpVel.y * tc, g_jumpVel.z * tc);
    }

    // Суперскорость
    bool running = PED::IS_PED_ON_FOOT(ped) && !ENTITY::IS_ENTITY_IN_AIR(ped) &&
                   (AI::IS_PED_SPRINTING(ped) || AI::IS_PED_RUNNING(ped));
    if (InputDown(cfg.supersonic) && running)
    {
        V3 f = ToV3(ENTITY::GET_ENTITY_FORWARD_VECTOR(ped));
        V3 v = ToV3(ENTITY::GET_ENTITY_VELOCITY(ped));
        float tc = TimeComp();
        ENTITY::SET_ENTITY_VELOCITY(ped, f.x * cfg.speedBoost * tc, f.y * cfg.speedBoost * tc, v.z);
        PushAround(ped, EntityPos(ped), 2.5f, cfg.speedBoost * 0.6f, f, 0.3f, 0.7f);
    }

    // При замедлении времени игрок двигается в обычном темпе
    PED::SET_PED_MOVE_RATE_OVERRIDE(ped, Clamp(TimeComp(), 1.0f, 10.0f));
}

void FlightTick(Ped ped, Player pl)
{
    if (PED::IS_PED_IN_ANY_VEHICLE(ped, FALSE))
    {
        StopFlight(ped);
        return;
    }
    if (g_flying) UpdateFlight(ped);
    else          UpdateGround(ped, pl);
}
