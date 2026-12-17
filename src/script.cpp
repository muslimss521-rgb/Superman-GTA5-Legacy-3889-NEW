// SuperHero V — мод суперсил в стиле Супермена для GTA V.
// Нативный ASI-плагин на ScriptHookV SDK (без ScriptHookVDotNet).

#include "script.h"
#include "config.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>

// ---------------------------------------------------------------------------
// Утилиты
// ---------------------------------------------------------------------------

struct V3
{
    float x, y, z;
    V3 operator+(const V3& o) const { return { x + o.x, y + o.y, z + o.z }; }
    V3 operator-(const V3& o) const { return { x - o.x, y - o.y, z - o.z }; }
    V3 operator*(float k)     const { return { x * k, y * k, z * k }; }
};

static V3    ToV3(const Vector3& v) { return { v.x, v.y, v.z }; }
static float Len(const V3& v)       { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
static float Dot(const V3& a, const V3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static V3 Norm(const V3& v)
{
    float l = Len(v);
    return l > 0.0001f ? v * (1.0f / l) : V3{ 0, 0, 0 };
}
static float Clamp(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
static float Rad(float deg) { return deg * 0.01745329252f; }

// Нативы SDK принимают char*, а не const char*
static char* S(const char* s)        { return const_cast<char*>(s); }
static char* S(const std::string& s) { return const_cast<char*>(s.c_str()); }

#define SHV_VERSION "v9"

static void Notify(const char* text)
{
    UI::_SET_NOTIFICATION_TEXT_ENTRY(S("STRING"));
    UI::_ADD_TEXT_COMPONENT_STRING(S(text));
    UI::_DRAW_NOTIFICATION(FALSE, FALSE);
}

static V3 EntityPos(Entity e) { return ToV3(ENTITY::GET_ENTITY_COORDS(e, TRUE)); }

// ---------------------------------------------------------------------------
// Клавиатура (только когда окно игры активно)
// ---------------------------------------------------------------------------

static bool g_keyCur[256];
static bool g_keyPrev[256];

static bool GameFocused()
{
    static HWND gameWnd = nullptr;
    if (!gameWnd) gameWnd = FindWindowA("grcWindow", nullptr);
    return gameWnd == nullptr || GetForegroundWindow() == gameWnd;
}

static void PollKeys()
{
    bool focused = GameFocused();
    for (int i = 0; i < 256; ++i)
    {
        g_keyPrev[i] = g_keyCur[i];
        g_keyCur[i]  = focused && (GetAsyncKeyState(i) & 0x8000) != 0;
    }
}

static bool KeyDown(int vk)    { return vk > 0 && vk < 256 && g_keyCur[vk]; }
static bool KeyPressed(int vk) { return vk > 0 && vk < 256 && g_keyCur[vk] && !g_keyPrev[vk]; }

// ---------------------------------------------------------------------------
// Камера
// ---------------------------------------------------------------------------

static V3 CamRot() { return ToV3(CAM::GET_GAMEPLAY_CAM_ROT(2)); }

static V3 CamForward()
{
    V3 r = CamRot();
    float p = Rad(r.x), y = Rad(r.z);
    return { -sinf(y) * cosf(p), cosf(y) * cosf(p), sinf(p) };
}

static V3 CamRight()
{
    float y = Rad(CamRot().z);
    return { cosf(y), sinf(y), 0.0f };
}

// ---------------------------------------------------------------------------
// Состояние
// ---------------------------------------------------------------------------

static bool  g_enabled   = true;
static bool  g_flying    = false;
static bool  g_diving    = false; // пике (K)
static bool  g_dropping  = false; // свободное падение вместо парашюта
static V3    g_vel       = { 0, 0, 0 };

enum FlightAnim { ANIM_NONE, ANIM_FLY, ANIM_HOVER, ANIM_BOOST, ANIM_DROP };
static int   g_curAnim   = ANIM_NONE;

static const Hash PARACHUTE_HASH = 0xFBAB5776; // GADGET_PARACHUTE
static DWORD g_lastShot  = 0;
static DWORD g_flyStart  = 0;

static int g_entBuf[1024];

// ---------------------------------------------------------------------------
// Анимации
// ---------------------------------------------------------------------------

static bool EnsureAnimDict(const std::string& dict)
{
    if (STREAMING::HAS_ANIM_DICT_LOADED(S(dict))) return true;
    STREAMING::REQUEST_ANIM_DICT(S(dict));
    return false; // догрузится в следующих кадрах
}

static void PlayFlightAnim(Ped ped, int which)
{
    const std::string* name = &cfg.hoverAnim;
    if (which == ANIM_FLY)   name = &cfg.flyAnim;
    if (which == ANIM_BOOST) name = &cfg.boostAnim;
    if (which == ANIM_DROP)  name = &cfg.dropAnim;

    static int   missing   = 0;
    static DWORD lastReset = 0;
    if (g_curAnim == which)
    {
        if (ENTITY::IS_ENTITY_PLAYING_ANIM(ped, S(cfg.animDict), S(*name), 3)) { missing = 0; return; }
        // Анимацию что-то перебило надолго — один раз сбрасываем и сразу включаем снова
        if (++missing < 15) return;
        missing = 0;
        if (GetTickCount() - lastReset > 1000)
        {
            AI::CLEAR_PED_TASKS_IMMEDIATELY(ped);
            lastReset = GetTickCount();
        }
    }
    if (!EnsureAnimDict(cfg.animDict))
        return;

    // Флаги (AnimFlags в .ini), по умолчанию 2057 = 1 + 8 + 2048:
    //   1    — зациклить
    //   8    — анимацию нельзя прервать (игра не перебьёт её позой падения/парашюта)
    //   2048 — анимация игнорирует гравитацию
    // AnimLock=1 — не даёт анимации сдвигать персонажа (фиксирует его на месте)
    BOOL lock = cfg.animLock ? TRUE : FALSE;
    AI::TASK_PLAY_ANIM(ped, S(cfg.animDict), S(*name), 8.0f, -8.0f, -1, cfg.animFlags, 0.0f, lock, lock, lock);
    g_curAnim = which;
}

// ---------------------------------------------------------------------------
// Физика: толкаем людей и машины
// ---------------------------------------------------------------------------

static void PushPed(Ped target, const V3& dir, float force)
{
    PED::SET_PED_TO_RAGDOLL(target, 4000, 4000, 0, FALSE, FALSE, FALSE);
    ENTITY::APPLY_FORCE_TO_ENTITY(target, 1, dir.x * force, dir.y * force, dir.z * force,
                                  0.0f, 0.0f, 0.0f, 0, FALSE, TRUE, TRUE, FALSE, TRUE);
}

static void PushVehicle(Vehicle veh, const V3& dir, float speed)
{
    V3 cur = ToV3(ENTITY::GET_ENTITY_VELOCITY(veh));
    V3 nv  = cur + dir * speed;
    ENTITY::SET_ENTITY_VELOCITY(veh, nv.x, nv.y, nv.z);
}

// Всё в радиусе отлетает от center; bias добавляет направление (например, по ходу полёта)
static void PushAround(Ped self, const V3& center, float radius, float force, const V3& bias, float lift)
{
    int n = worldGetAllPeds(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        Ped p = g_entBuf[i];
        if (p == self || PED::IS_PED_IN_ANY_VEHICLE(p, FALSE)) continue;
        V3 d = EntityPos(p) - center;
        float dist = Len(d);
        if (dist > radius) continue;
        V3 dir = Norm(Norm(d) + bias);
        dir.z += lift;
        PushPed(p, Norm(dir), force * (1.0f - dist / radius * 0.6f));
    }

    n = worldGetAllVehicles(g_entBuf, 1024);
    Vehicle own = PED::GET_VEHICLE_PED_IS_IN(self, TRUE);
    for (int i = 0; i < n; ++i)
    {
        Vehicle v = g_entBuf[i];
        if (v == own && PED::IS_PED_IN_VEHICLE(self, v, FALSE)) continue;
        V3 d = EntityPos(v) - center;
        float dist = Len(d);
        if (dist > radius) continue;
        V3 dir = Norm(Norm(d) + bias);
        dir.z += lift;
        PushVehicle(v, Norm(dir), force * 0.6f * (1.0f - dist / radius * 0.6f));
    }
}

static void Shockwave(Ped ped)
{
    V3 p = EntityPos(ped);
    // Невидимый взрыв без урона: звук + тряска камеры
    FIRE::ADD_EXPLOSION(p.x, p.y, p.z - 1.0f, 2, 0.0f, TRUE, TRUE, 1.5f);
    CAM::SHAKE_GAMEPLAY_CAM(S("LARGE_EXPLOSION_SHAKE"), 0.6f);
    PushAround(ped, p, cfg.shockwaveRadius, cfg.shockwaveForce, { 0, 0, 0 }, 0.6f);
}

// ---------------------------------------------------------------------------
// Пассивные способности
// ---------------------------------------------------------------------------

static void ApplyPassive(Ped ped, Player pl)
{
    PLAYER::SET_PLAYER_INVINCIBLE(pl, TRUE);
    ENTITY::SET_ENTITY_INVINCIBLE(ped, TRUE);
    PED::SET_PED_CAN_RAGDOLL(ped, FALSE);
    PED::SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT(ped, FALSE);
    PLAYER::SET_PLAYER_MELEE_WEAPON_DAMAGE_MODIFIER(pl, cfg.meleeMultiplier);
    PLAYER::SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER(pl, 1.49f);

    if (cfg.disableParachute)
    {
        // Парашют отключён полностью: забираем его и блокируем кнопки раскрытия
        // Убираем каждый кадр: тренеры и миссии могут выдавать парашют снова
        WEAPON::REMOVE_WEAPON_FROM_PED(ped, PARACHUTE_HASH);
        PLAYER::SET_AUTO_GIVE_PARACHUTE_WHEN_ENTER_PLANE(pl, FALSE);
        CONTROLS::DISABLE_CONTROL_ACTION(0, 144, TRUE); // ParachuteDeploy
        CONTROLS::DISABLE_CONTROL_ACTION(0, 145, TRUE); // ParachuteDetach
    }
}

// Игра пытается перевести персонажа в прыжок с парашютом / скайдайв
static bool InParachuteState(Ped ped)
{
    return PED::GET_PED_PARACHUTE_STATE(ped) != -1 || PED::IS_PED_IN_PARACHUTE_FREE_FALL(ped);
}

// Без парашюта игра всё равно включает позу скайдайва при долгом падении.
// Ловим падение заранее: персонаж в воздухе, высоко и летит вниз.
static bool AboutToSkydive(Ped ped)
{
    if (InParachuteState(ped)) return true;
    if (!ENTITY::IS_ENTITY_IN_AIR(ped)) return false;
    float h  = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped);
    float vz = ToV3(ENTITY::GET_ENTITY_VELOCITY(ped)).z;
    // Перехватываем сразу, как только персонаж начал опускаться с высоты:
    // при прыжке с обрыва игра включает скайдайв почти мгновенно
    return h > 3.0f && (vz < -1.0f || PED::IS_PED_FALLING(ped));
}

// ---------------------------------------------------------------------------
// «Якорь»: невидимый объект, к которому крепится персонаж во время падения.
// Прикреплённый персонаж для игры не падает, поэтому скайдайв не включается вообще.
// ---------------------------------------------------------------------------

static Object g_anchor = 0;

static bool AnchorActive(Ped ped)
{
    return g_anchor && ENTITY::DOES_ENTITY_EXIST(g_anchor) && ENTITY::IS_ENTITY_ATTACHED(ped);
}

static bool AttachToAnchor(Ped ped)
{
    if (AnchorActive(ped)) return true;

    Hash model = GAMEPLAY::GET_HASH_KEY(S("prop_golf_ball"));
    STREAMING::REQUEST_MODEL(model);
    DWORD t0 = GetTickCount();
    while (!STREAMING::HAS_MODEL_LOADED(model) && GetTickCount() - t0 < 1000)
        scriptWait(0);
    if (!STREAMING::HAS_MODEL_LOADED(model)) return false;

    V3 p = EntityPos(ped);
    if (!g_anchor || !ENTITY::DOES_ENTITY_EXIST(g_anchor))
        g_anchor = OBJECT::CREATE_OBJECT(model, p.x, p.y, p.z, FALSE, FALSE, FALSE);
    STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(model);
    if (!g_anchor) return false;

    ENTITY::SET_ENTITY_VISIBLE(g_anchor, FALSE, FALSE);
    ENTITY::SET_ENTITY_COLLISION(g_anchor, FALSE, FALSE);
    ENTITY::FREEZE_ENTITY_POSITION(g_anchor, TRUE);
    ENTITY::SET_ENTITY_COORDS_NO_OFFSET(g_anchor, p.x, p.y, p.z, FALSE, FALSE, FALSE);

    AI::CLEAR_PED_TASKS_IMMEDIATELY(ped); // обрываем скайдайв, если он уже начался
    ENTITY::ATTACH_ENTITY_TO_ENTITY(ped, g_anchor, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                                    FALSE, FALSE, FALSE, FALSE, 2, TRUE);
    g_curAnim = ANIM_NONE;
    return true;
}

static void DetachFromAnchor(Ped ped)
{
    if (ENTITY::IS_ENTITY_ATTACHED(ped))
        ENTITY::DETACH_ENTITY(ped, TRUE, TRUE);
    if (g_anchor && ENTITY::DOES_ENTITY_EXIST(g_anchor))
    {
        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(g_anchor, TRUE, TRUE);
        OBJECT::DELETE_OBJECT(&g_anchor);
    }
    g_anchor = 0;
}

static void RemovePassive(Ped ped, Player pl)
{
    PLAYER::SET_PLAYER_INVINCIBLE(pl, FALSE);
    ENTITY::SET_ENTITY_INVINCIBLE(ped, FALSE);
    PED::SET_PED_CAN_RAGDOLL(ped, TRUE);
    PED::SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT(ped, TRUE);
    PLAYER::SET_PLAYER_MELEE_WEAPON_DAMAGE_MODIFIER(pl, 1.0f);
    PLAYER::SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER(pl, 1.0f);
}

// ---------------------------------------------------------------------------
// Полёт
// ---------------------------------------------------------------------------

static void StartFlight(Ped ped)
{
    g_flying   = true;
    g_diving   = false;
    g_dropping = false;
    g_curAnim  = ANIM_NONE;
    g_flyStart = GetTickCount();
    g_vel      = ToV3(ENTITY::GET_ENTITY_VELOCITY(ped));

    // Если игра уже включила скайдайв/парашют — обрываем его сразу
    if (AboutToSkydive(ped)) AI::CLEAR_PED_TASKS_IMMEDIATELY(ped);
    else                     AI::CLEAR_PED_TASKS(ped);
    ENTITY::SET_ENTITY_HAS_GRAVITY(ped, FALSE);

    PED::SET_PED_CAN_HEAD_IK(ped, TRUE);

    // Взлёт с земли
    if (!ENTITY::IS_ENTITY_IN_AIR(ped))
        g_vel.z = 12.0f;
}

static void StopFlight(Ped ped)
{
    if (!g_flying) return;
    DetachFromAnchor(ped);
    g_flying   = false;
    g_diving   = false;
    g_dropping = false;
    g_curAnim  = ANIM_NONE;
    ENTITY::SET_ENTITY_HAS_GRAVITY(ped, TRUE);
    // Анимация «непрерываемая», поэтому снимаем её явно и сразу
    const std::string* clips[] = { &cfg.flyAnim, &cfg.boostAnim, &cfg.hoverAnim, &cfg.dropAnim };
    for (const std::string* c : clips)
        AI::STOP_ANIM_TASK(ped, S(cfg.animDict), S(*c), -8.0f);
    AI::CLEAR_PED_TASKS_IMMEDIATELY(ped);
    AI::TASK_CLEAR_LOOK_AT(ped);
    PED::SET_PED_CAN_HEAD_IK(ped, TRUE);
    V3 r = CamRot();
    ENTITY::SET_ENTITY_ROTATION(ped, 0.0f, 0.0f, r.z, 2, TRUE);
}

// Анимация из .ycd поворачивает голову вбок. Поверх неё включаем «взгляд»
// персонажа вперёд — игра доворачивает голову в нужную сторону.
static void FixHead(Ped ped, V3 dir)
{
    if (!cfg.headFix) return;
    static DWORD last = 0;
    DWORD now = GetTickCount();
    if (now - last < 250) return;
    last = now;

    dir.z = Clamp(dir.z, -0.5f, 0.5f);
    V3 head   = ToV3(PED::GET_PED_BONE_COORDS(ped, 31086, 0.0f, 0.0f, 0.0f));
    V3 target = head + Norm(dir) * 15.0f;
    PED::SET_PED_CAN_HEAD_IK(ped, TRUE);
    AI::TASK_LOOK_AT_COORD(ped, target.x, target.y, target.z, 1000.0f, 0, 3);
}

// H в воздухе: высоко — падаем своей анимацией (без парашюта), низко — просто встаём
static void RequestStop(Ped ped)
{
    if (ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped) > 3.0f)
    {
        g_dropping = true;
        g_diving   = false;
    }
    else
    {
        StopFlight(ped);
    }
}

static void UpdateFlight(Ped ped)
{
    // Отключаем стандартные действия, чтобы персонаж не «шагал» в воздухе
    static const int disabled[] = { 21, 22, 30, 31, 32, 33, 34, 35, 36, 44 };
    for (int c : disabled) CONTROLS::DISABLE_CONTROL_ACTION(0, c, TRUE);

    float dt = GAMEPLAY::GET_FRAME_TIME();
    V3 camRot = CamRot();
    V3 fwd    = CamForward();
    V3 right  = CamRight();

    // WASD / левый стик
    float moveF = -CONTROLS::GET_DISABLED_CONTROL_NORMAL(0, 31);
    float moveR =  CONTROLS::GET_DISABLED_CONTROL_NORMAL(0, 30);
    float moveU = (KeyDown(cfg.keyAscend) ? 1.0f : 0.0f) - (KeyDown(cfg.keyDescend) ? 1.0f : 0.0f);

    bool  boost = KeyDown(cfg.keyBoost);
    float speed = boost ? cfg.boostSpeed : cfg.flySpeed;

    if (KeyPressed(cfg.keyGroundPound)) { g_diving = true; g_dropping = false; }

    // Во время падения: пробел — снова зависнуть
    if (g_dropping && KeyPressed(cfg.keyAscend)) g_dropping = false;

    V3 target;
    float accel = cfg.acceleration;
    if (g_diving)
    {
        target = { 0.0f, 0.0f, -cfg.diveSpeed };
        accel  = 6.0f;
    }
    else if (g_dropping)
    {
        // Своя «гравитация»: горизонталь гаснет, вниз разгоняемся
        target = { g_vel.x * 0.5f, g_vel.y * 0.5f, -cfg.diveSpeed * 0.8f };
        accel  = 1.2f;
    }
    else
    {
        target = fwd * (moveF * speed) + right * (moveR * speed * 0.7f) + V3{ 0, 0, moveU * cfg.verticalSpeed };
    }

    float k = 1.0f - expf(-accel * dt);
    g_vel = g_vel + (target - g_vel) * k;

    // Скайдайв включается, когда игра видит быстрое падение.
    // Поэтому при движении вниз двигаем персонажа сами, а скорость для игры = 0.
    bool manualMove = g_diving || g_dropping || g_vel.z < -8.0f;
    if (manualMove && AttachToAnchor(ped))
    {
        V3 p    = ToV3(ENTITY::GET_ENTITY_COORDS(g_anchor, TRUE));
        V3 step = g_vel * dt;
        float hNow = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped);
        if (hNow + step.z < 1.0f) step.z = 1.0f - hNow; // не проваливаемся под землю
        ENTITY::SET_ENTITY_COORDS_NO_OFFSET(g_anchor, p.x + step.x, p.y + step.y, p.z + step.z, FALSE, FALSE, FALSE);
    }
    else
    {
        if (AnchorActive(ped)) { DetachFromAnchor(ped); g_curAnim = ANIM_NONE; }
        ENTITY::SET_ENTITY_VELOCITY(ped, g_vel.x, g_vel.y, g_vel.z);
    }

    // Поворот тела: летим «рыбкой» по направлению камеры, висим — вертикально
    float curSpeed = Len(g_vel);
    bool  moving   = !g_diving && !g_dropping && moveF > 0.15f && curSpeed > 4.0f;
    float pitch    = 0.0f;
    int   anim     = ANIM_HOVER;
    if (g_diving)        { pitch = -80.0f; anim = ANIM_BOOST; } // головой вниз
    else if (g_dropping) { anim = ANIM_DROP; }
    else if (moving)     { pitch = Clamp(camRot.x, -70.0f, 70.0f); anim = boost ? ANIM_BOOST : ANIM_FLY; }
    ENTITY::SET_ENTITY_ROTATION(AnchorActive(ped) ? g_anchor : ped, pitch, 0.0f, camRot.z, 2, TRUE);
    PlayFlightAnim(ped, anim);
    FixHead(ped, (moving || g_diving) && curSpeed > 1.0f ? Norm(g_vel) : CamForward());

    // Таран: на большой скорости сносим всё на пути
    if (curSpeed > 35.0f)
        PushAround(ped, EntityPos(ped), 4.0f, cfg.ramForce, Norm(g_vel), 0.3f);

    // Приземление
    if (GetTickCount() - g_flyStart < 500) return; // не садимся сразу после взлёта
    float h = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped);
    float horiz = sqrtf(g_vel.x * g_vel.x + g_vel.y * g_vel.y);
    if (h < 1.6f && g_vel.z < -2.0f && (g_diving || g_dropping || horiz < 15.0f))
    {
        bool hard = g_diving || g_vel.z < -20.0f;
        StopFlight(ped);
        ENTITY::SET_ENTITY_VELOCITY(ped, 0.0f, 0.0f, 0.0f);
        if (hard) Shockwave(ped);
    }
}

// ---------------------------------------------------------------------------
// Способности на земле
// ---------------------------------------------------------------------------

static void UpdateGround(Ped ped, Player pl)
{
    if (cfg.superJump) GAMEPLAY::SET_SUPER_JUMP_THIS_FRAME(pl);

    // Строго без парашюта: как только игра начинает скайдайв — перехватываем
    // и падаем своей анимацией с супер-приземлением
    if (cfg.disableParachute && AboutToSkydive(ped))
    {
        StartFlight(ped);
        g_dropping = true;
        return;
    }

    // Пробел в воздухе (после прыжка) — сразу взлетаем
    if (ENTITY::IS_ENTITY_IN_AIR(ped) && KeyPressed(cfg.keyAscend) &&
        ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped) > 2.0f)
    {
        StartFlight(ped);
        return;
    }

    // Супербег
    if (cfg.superRun && AI::IS_PED_SPRINTING(ped) && KeyDown(cfg.keyBoost) && !ENTITY::IS_ENTITY_IN_AIR(ped))
    {
        V3 f   = ToV3(ENTITY::GET_ENTITY_FORWARD_VECTOR(ped));
        V3 vel = ToV3(ENTITY::GET_ENTITY_VELOCITY(ped));
        ENTITY::SET_ENTITY_VELOCITY(ped, f.x * cfg.superRunSpeed, f.y * cfg.superRunSpeed, vel.z);
        PushAround(ped, EntityPos(ped), 2.5f, cfg.ramForce * 0.7f, f, 0.3f);
    }
}

// Суперудар: кого ударили кулаком — улетает
static void UpdatePunch(Ped ped)
{
    V3 me = EntityPos(ped);

    int n = worldGetAllPeds(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        Ped p = g_entBuf[i];
        if (p == ped) continue;
        V3 d = EntityPos(p) - me;
        if (Len(d) > 3.0f) continue;
        if (ENTITY::HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY(p, ped, TRUE))
        {
            V3 dir = Norm(Norm(d) + V3{ 0, 0, 0.4f });
            PushPed(p, dir, cfg.punchForce);
            ENTITY::CLEAR_ENTITY_LAST_DAMAGE_ENTITY(p);
        }
    }

    n = worldGetAllVehicles(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        Vehicle v = g_entBuf[i];
        V3 d = EntityPos(v) - me;
        if (Len(d) > 4.5f) continue;
        if (ENTITY::HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY(v, ped, TRUE))
        {
            V3 dir = Norm(Norm(d) + V3{ 0, 0, 0.3f });
            PushVehicle(v, dir, cfg.punchForce * 0.5f);
            ENTITY::CLEAR_ENTITY_LAST_DAMAGE_ENTITY(v);
        }
    }
}

// Бросок ближайшей машины туда, куда смотрит камера
static void ThrowVehicle(Ped ped)
{
    V3 me  = EntityPos(ped);
    V3 fwd = ToV3(ENTITY::GET_ENTITY_FORWARD_VECTOR(ped));

    Vehicle best = 0;
    float   bestDist = 8.0f;
    int n = worldGetAllVehicles(g_entBuf, 1024);
    for (int i = 0; i < n; ++i)
    {
        V3 d = EntityPos(g_entBuf[i]) - me;
        float dist = Len(d);
        if (dist < bestDist && Dot(Norm(d), fwd) > 0.2f)
        {
            best = g_entBuf[i];
            bestDist = dist;
        }
    }
    if (!best) return;

    V3 dir = Norm(CamForward() + V3{ 0, 0, 0.25f });
    V3 v   = dir * cfg.throwSpeed;
    ENTITY::SET_ENTITY_VELOCITY(best, v.x, v.y, v.z);
    CAM::SHAKE_GAMEPLAY_CAM(S("SMALL_EXPLOSION_SHAKE"), 0.3f);
}

// ---------------------------------------------------------------------------
// Тепловое зрение
// ---------------------------------------------------------------------------

// Луч из камеры: куда смотрит прицел, туда и бьёт лазер. Останавливается на стенах.
static bool RaycastFromCamera(Ped ped, float range, V3& hitPos, Entity& hitEnt)
{
    V3 cam = ToV3(CAM::GET_GAMEPLAY_CAM_COORD());
    V3 end = cam + CamForward() * range;
    int ray = WORLDPROBE::_CAST_RAY_POINT_TO_POINT(cam.x, cam.y, cam.z, end.x, end.y, end.z, -1, ped, 7);
    BOOL hit = FALSE; Vector3 pos, normal; Entity ent = 0;
    WORLDPROBE::_GET_RAYCAST_RESULT(ray, &hit, &pos, &normal, &ent);
    if (hit)
    {
        hitPos = ToV3(pos);
        hitEnt = ent;
        return true;
    }
    hitPos = end;
    hitEnt = 0;
    return false;
}

// Толстый луч: DRAW_LINE рисует линию в 1 пиксель, поэтому рисуем пучок
// параллельных линий вокруг оси — снаружи красный, в центре почти белый.
static void DrawBeam(const V3& from, const V3& to, float width)
{
    V3 axis = Norm(to - from);
    V3 up   = fabsf(axis.z) < 0.9f ? V3{ 0, 0, 1 } : V3{ 1, 0, 0 };
    V3 a = Norm(V3{ axis.y * up.z - axis.z * up.y, axis.z * up.x - axis.x * up.z, axis.x * up.y - axis.y * up.x });
    V3 b = V3{ axis.y * a.z - axis.z * a.y, axis.z * a.x - axis.x * a.z, axis.x * a.y - axis.y * a.x };

    const int rings = 8;
    for (int i = 0; i < rings; ++i)
    {
        float ang = i * 6.2831853f / rings;
        V3 off = (a * cosf(ang) + b * sinf(ang)) * width;
        GRAPHICS::DRAW_LINE(from.x + off.x, from.y + off.y, from.z + off.z,
                            to.x + off.x * 3.0f, to.y + off.y * 3.0f, to.z + off.z * 3.0f,
                            cfg.heatR, cfg.heatG, cfg.heatB, 200);
    }
    V3 in = a * (width * 0.4f);
    GRAPHICS::DRAW_LINE(from.x, from.y, from.z, to.x, to.y, to.z, 255, 220, 180, 255);
    GRAPHICS::DRAW_LINE(from.x + in.x, from.y + in.y, from.z + in.z, to.x + in.x, to.y + in.y, to.z + in.z, 255, 160, 120, 255);
    GRAPHICS::DRAW_LINE(from.x - in.x, from.y - in.y, from.z - in.z, to.x - in.x, to.y - in.y, to.z - in.z, 255, 160, 120, 255);
}

static void DrawGlow(const V3& p, float size, int alpha)
{
    // маркер 28 — шар
    GRAPHICS::DRAW_MARKER(28, p.x, p.y, p.z, 0, 0, 0, 0, 0, 0, size, size, size,
                          cfg.heatR, cfg.heatG, cfg.heatB, alpha, FALSE, FALSE, 2, FALSE, nullptr, nullptr, FALSE);
}

static void ImpactSparks(const V3& p)
{
    if (!STREAMING::HAS_NAMED_PTFX_ASSET_LOADED(S(cfg.heatFxAsset)))
    {
        STREAMING::REQUEST_NAMED_PTFX_ASSET(S(cfg.heatFxAsset));
        return;
    }
    GRAPHICS::_SET_PTFX_ASSET_NEXT_CALL(S(cfg.heatFxAsset));
    GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(S(cfg.heatFxName), p.x, p.y, p.z, 0, 0, 0, cfg.heatFxScale, FALSE, FALSE, FALSE);
}

// Нагрев: чем дольше держишь луч на одной цели, тем сильнее эффект
static Entity g_heatTarget   = 0;
static float  g_heatTime     = 0.0f;
static DWORD  g_lastFire     = 0;
static DWORD  g_lastSparks   = 0;

static void ApplyHeat(Ped ped, Entity ent, const V3& hitPos, float dt)
{
    DWORD now = GetTickCount();

    if (ent != g_heatTarget) { g_heatTarget = ent; g_heatTime = 0.0f; }
    g_heatTime += dt;

    if (now - g_lastSparks > 90) { ImpactSparks(hitPos); g_lastSparks = now; }

    int type = ent ? ENTITY::GET_ENTITY_TYPE(ent) : 0; // 1 — человек, 2 — машина, 3 — объект
    if (type == 1 && ent != ped)
    {
        if (g_heatTime > cfg.heatIgnitePed && !FIRE::IS_ENTITY_ON_FIRE(ent))
            FIRE::START_ENTITY_FIRE(ent);
    }
    else if (type == 2)
    {
        if (g_heatTime > cfg.heatExplodeCar)
        {
            VEHICLE::EXPLODE_VEHICLE(ent, TRUE, FALSE);
            g_heatTime = 0.0f;
        }
        else if (g_heatTime > cfg.heatExplodeCar * 0.5f && !FIRE::IS_ENTITY_ON_FIRE(ent))
        {
            FIRE::START_ENTITY_FIRE(ent);
        }
    }
    else if (cfg.heatFireOnGround && g_heatTime > cfg.heatIgniteGround && now - g_lastFire > 1200)
    {
        FIRE::START_SCRIPT_FIRE(hitPos.x, hitPos.y, hitPos.z, 2, FALSE);
        g_lastFire = now;
    }
}

static void UpdateHeatVision(Ped ped)
{
    if (!KeyDown(cfg.keyHeatVision))
    {
        g_heatTarget = 0;
        g_heatTime   = 0.0f;
        return;
    }

    float dt  = GAMEPLAY::GET_FRAME_TIME();
    V3 dir    = CamForward();
    V3 right  = CamRight();

    if (!g_flying)
        ENTITY::SET_ENTITY_HEADING(ped, CamRot().z);

    V3 hitPos; Entity hitEnt;
    bool hit = RaycastFromCamera(ped, cfg.heatRange, hitPos, hitEnt);

    // Глаза: от кости головы чуть вперёд и вверх
    V3 head = ToV3(PED::GET_PED_BONE_COORDS(ped, 31086, 0.0f, 0.0f, 0.0f));
    head.z += 0.06f;
    V3 eyeL = head + right * -0.033f + dir * 0.11f;
    V3 eyeR = head + right *  0.033f + dir * 0.11f;

    // Лёгкое мерцание, чтобы луч «жил»
    float flicker = 0.85f + 0.15f * (float)(rand() % 100) / 100.0f;
    float w = cfg.heatWidth * flicker;

    DrawBeam(eyeL, hitPos, w);
    DrawBeam(eyeR, hitPos, w);
    DrawGlow(eyeL, 0.035f, 230);
    DrawGlow(eyeR, 0.035f, 230);
    GRAPHICS::DRAW_LIGHT_WITH_RANGE(head.x + dir.x * 0.25f, head.y + dir.y * 0.25f, head.z + dir.z * 0.25f,
                                    cfg.heatR, cfg.heatG, cfg.heatB, 2.5f, 8.0f);

    if (hit)
    {
        DrawGlow(hitPos, 0.25f * flicker, 180);
        GRAPHICS::DRAW_LIGHT_WITH_RANGE(hitPos.x, hitPos.y, hitPos.z, cfg.heatR, cfg.heatG / 2 + 40, 0, 4.0f, 12.0f);
        ApplyHeat(ped, hitEnt, hitPos, dt);
    }

    // Урон: пуля от глаз до точки попадания
    if (cfg.heatDamage > 0)
    {
        Hash weapon = GAMEPLAY::GET_HASH_KEY(S(cfg.heatWeapon));
        if (!WEAPON::HAS_WEAPON_ASSET_LOADED(weapon))
            WEAPON::REQUEST_WEAPON_ASSET(weapon, 31, 0);

        DWORD now = GetTickCount();
        if (now - g_lastShot >= (DWORD)cfg.heatInterval && WEAPON::HAS_WEAPON_ASSET_LOADED(weapon))
        {
            V3 from = head + dir * 1.2f; // чуть впереди, чтобы не попасть в себя
            V3 to   = hitPos + dir * 0.5f;
            GAMEPLAY::SHOOT_SINGLE_BULLET_BETWEEN_COORDS(from.x, from.y, from.z, to.x, to.y, to.z,
                                                         cfg.heatDamage, TRUE, weapon, ped, TRUE, FALSE, 3000.0f);
            g_lastShot = now;
        }
    }
}

// ---------------------------------------------------------------------------
// Главный цикл
// ---------------------------------------------------------------------------

// Отладка (F8): показывает, что мод сейчас делает с персонажем
static bool g_debug = false;

static void DrawLine2D(float y, const char* text)
{
    UI::SET_TEXT_FONT(0);
    UI::SET_TEXT_SCALE(0.0f, 0.32f);
    UI::SET_TEXT_COLOUR(255, 255, 0, 255);
    UI::SET_TEXT_OUTLINE();
    UI::_SET_TEXT_ENTRY(S("STRING"));
    UI::_ADD_TEXT_COMPONENT_STRING(S(text));
    UI::_DRAW_TEXT(0.30f, y);
}

static void DrawDebug(Ped ped)
{
    char buf[160];
    V3 v = ToV3(ENTITY::GET_ENTITY_VELOCITY(ped));
    snprintf(buf, sizeof(buf), "SuperHero V %s  mod:%d fly:%d drop:%d dive:%d anchor:%d",
              SHV_VERSION, g_enabled, g_flying, g_dropping, g_diving, AnchorActive(ped) ? 1 : 0);
    DrawLine2D(0.05f, buf);
    snprintf(buf, sizeof(buf), "h:%.1f vz:%.1f inAir:%d falling:%d chuteState:%d freefall:%d hasChute:%d",
              ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped), v.z,
              ENTITY::IS_ENTITY_IN_AIR(ped), PED::IS_PED_FALLING(ped),
              PED::GET_PED_PARACHUTE_STATE(ped), PED::IS_PED_IN_PARACHUTE_FREE_FALL(ped),
              WEAPON::HAS_PED_GOT_WEAPON(ped, PARACHUTE_HASH, FALSE));
    DrawLine2D(0.08f, buf);
    snprintf(buf, sizeof(buf), "anim:%d dictLoaded:%d playing:%d",
              g_curAnim, STREAMING::HAS_ANIM_DICT_LOADED(S(cfg.animDict)),
              g_curAnim ? ENTITY::IS_ENTITY_PLAYING_ANIM(ped, S(cfg.animDict),
                  S(g_curAnim == ANIM_FLY ? cfg.flyAnim : g_curAnim == ANIM_BOOST ? cfg.boostAnim :
                    g_curAnim == ANIM_DROP ? cfg.dropAnim : cfg.hoverAnim), 3) : 0);
    DrawLine2D(0.11f, buf);
}

static void Update()
{
    PollKeys();

    Ped    ped = PLAYER::PLAYER_PED_ID();
    Player pl  = PLAYER::PLAYER_ID();

    if (KeyPressed(cfg.keyDebug)) g_debug = !g_debug;
    if (g_debug) DrawDebug(ped);

    if (KeyPressed(cfg.keyToggleMod))
    {
        g_enabled = !g_enabled;
        if (g_enabled)
        {
            LoadConfig(); // правки в .ini подхватываются без перезапуска
            Notify("~b~SuperHero V " SHV_VERSION "~s~: силы ~g~включены");
        }
        else
        {
            StopFlight(ped);
            RemovePassive(ped, pl);
            Notify("~b~SuperHero V~s~: силы ~r~выключены");
        }
    }
    if (!g_enabled) return;

    if (!ENTITY::DOES_ENTITY_EXIST(ped) || ENTITY::IS_ENTITY_DEAD(ped))
    {
        if (g_flying) DetachFromAnchor(ped);
        g_flying = false;
        return;
    }

    ApplyPassive(ped, pl);

    if (PED::IS_PED_IN_ANY_VEHICLE(ped, FALSE))
    {
        StopFlight(ped);
        return;
    }

    if (KeyPressed(cfg.keyFly))
    {
        if (g_flying && !g_dropping) RequestStop(ped);
        else if (g_flying)           g_dropping = false; // H во время падения — зависнуть
        else                         StartFlight(ped);
    }

    if (g_flying) UpdateFlight(ped);
    else          UpdateGround(ped, pl);

    UpdateHeatVision(ped);
    UpdatePunch(ped);

    if (KeyPressed(cfg.keyThrow)) ThrowVehicle(ped);
}

void ScriptMain()
{
    LoadConfig();
    g_enabled = cfg.enabledOnStart;
    if (g_enabled) Notify("~b~SuperHero V " SHV_VERSION "~s~ загружен. ~y~F7~s~ — вкл/выкл, ~y~H~s~ — полёт, ~y~F8~s~ — отладка");

    while (true)
    {
        Update();
        scriptWait(0);
    }
}
