#include "common.h"

// Three flight states: W = hover/cruise, W+Shift = boost,
// double-tap Shift = superboost.
static int g_flightMode = 0;
static DWORD g_lastShiftTap = 0;
static bool g_shiftTapArmed = false;
static bool g_landing = false;
static bool g_superboostLatched = false;
static bool g_wasSupersonic = false;
static bool g_hasBrokenSoundBarrier = false;
static std::string g_activeFlightDict;
static std::string g_activeFlightAnim;

static bool g_flightCameraShaking = false;

static void ResetFlightCameraEffects()
{
    if (g_flightCameraShaking)
        CAM::STOP_GAMEPLAY_CAM_SHAKING(TRUE);
    GRAPHICS::CLEAR_TIMECYCLE_MODIFIER();
    g_flightCameraShaking = false;
}

static void UpdateFlightCameraEffects(const V3& velocity)
{
    const float speed = Len(velocity);
    const float maxSpeed = (std::max)(1.0f, cfg.supersonicSpeed);
    const float speedRatio = Clamp(speed / maxSpeed, 0.0f, 1.0f);

    if (speed > 55.0f)
    {
        float shakeAmplitude = Clamp((speedRatio - 0.35f) * 0.7f, 0.05f, 0.45f);
        if (!g_flightCameraShaking)
        {
            CAM::SHAKE_GAMEPLAY_CAM("SKY_DIVING_SHAKE", shakeAmplitude);
            g_flightCameraShaking = true;
        }
        else
        {
            CAM::SET_GAMEPLAY_CAM_SHAKE_AMPLITUDE(shakeAmplitude);
        }

        GRAPHICS::SET_TIMECYCLE_MODIFIER("glasses_visored");
        GRAPHICS::SET_TIMECYCLE_MODIFIER_STRENGTH(speedRatio * 0.65f);
    }
    else
    {
        ResetFlightCameraEffects();
    }
}

// Sonic-boom impulse: apply a distance-faded force to nearby vehicles and NPCs.
static void ApplySonicBoomShockwave(Ped playerPed, const V3& playerPos,
                                    float radius, float forcePower)
{
    const int vehicleCount = GetVehicles(g_entBuf, 1024);
    for (int i = 0; i < vehicleCount && i < 1024; ++i)
    {
        Vehicle veh = g_entBuf[i];
        if (!ENTITY::DOES_ENTITY_EXIST(veh)) continue;

        V3 vehPos = EntityPos(veh);
        V3 offset = vehPos - playerPos;
        float dist = Len(offset);
        if (dist <= 0.1f || dist >= radius) continue;

        V3 pushDir = offset * (1.0f / dist);
        pushDir.z += 0.35f;
        float falloff = 1.0f - (dist / radius);
        float finalForce = forcePower * falloff;

        ENTITY::APPLY_FORCE_TO_ENTITY(
            veh, 1,
            pushDir.x * finalForce, pushDir.y * finalForce, pushDir.z * finalForce,
            0.0f, 0.0f, 0.0f,
            0, FALSE, TRUE, TRUE, FALSE, TRUE);
    }

    const int pedCount = GetPeds(g_entBuf2, 1024);
    for (int i = 0; i < pedCount && i < 1024; ++i)
    {
        Ped target = g_entBuf2[i];
        if (!ENTITY::DOES_ENTITY_EXIST(target) || target == playerPed) continue;

        V3 targetPos = EntityPos(target);
        V3 offset = targetPos - playerPos;
        float dist = Len(offset);
        if (dist <= 0.1f || dist >= radius) continue;

        PED::SET_PED_TO_RAGDOLL(target, 2000, 3000, 0, FALSE, FALSE, FALSE);

        V3 pushDir = offset * (1.0f / dist);
        pushDir.z += 0.5f;
        float falloff = 1.0f - (dist / radius);
        float finalForce = (forcePower * 0.6f) * falloff;

        ENTITY::APPLY_FORCE_TO_ENTITY(
            target, 1,
            pushDir.x * finalForce, pushDir.y * finalForce, pushDir.z * finalForce,
            0.0f, 0.0f, 0.0f,
            0, FALSE, TRUE, TRUE, FALSE, TRUE);
    }
}

static void StopFlightAnimation(Ped ped)
{
    if (!g_activeFlightDict.empty() && !g_activeFlightAnim.empty())
        AI::STOP_ANIM_TASK(ped, S(g_activeFlightDict), S(g_activeFlightAnim), 2.0f);
    g_activeFlightDict.clear();
    g_activeFlightAnim.clear();
}

// Suppress GTA's automatic parachute deployment while the mod is active.
// Generic falling is not used as a clear condition because it may be reported
// during legitimate Superman flight and would cancel the custom flight animation.
static void BlockParachuteAndFallState(Ped ped)
{
    const Hash parachuteHash = GAMEPLAY::GET_HASH_KEY("GADGET_PARACHUTE");
    if (WEAPON::HAS_PED_GOT_WEAPON(ped, parachuteHash, FALSE))
        WEAPON::REMOVE_WEAPON_FROM_PED(ped, parachuteHash);

    PED::SET_PED_CONFIG_FLAG(ped, 362, TRUE);
    PED::SET_PED_CONFIG_FLAG(ped, 60, FALSE);
    PED::SET_PED_RESET_FLAG(ped, 217, TRUE);

    CONTROLS::DISABLE_CONTROL_ACTION(0, 144, TRUE);
    CONTROLS::DISABLE_CONTROL_ACTION(0, 145, TRUE);

    // Clear only a confirmed parachute task, then let FlightTick reapply pose.
    if (g_flightMode != 0 && PED::GET_PED_PARACHUTE_STATE(ped) != -1)
    {
        AI::CLEAR_PED_TASKS_IMMEDIATELY(ped);
        g_activeFlightDict.clear();
        g_activeFlightAnim.clear();
    }
}

static void SetFlightAnimation(Ped ped, int mode)
{
    const std::string* dict = mode == 3 ? &cfg.supersonicDict : (mode == 2 ? &cfg.flyDict : &cfg.hoverDict);
    const std::string* anim = mode == 3 ? &cfg.supersonicAnim : (mode == 2 ? &cfg.flyAnim : &cfg.hoverAnim);
    if (*dict == g_activeFlightDict && *anim == g_activeFlightAnim) return;
    StopFlightAnimation(ped);
    if (!EnsureAnimDict(*dict)) return;
    AI::TASK_PLAY_ANIM(ped, S(*dict), S(*anim), 8.0f, -8.0f, -1, cfg.animFlags, 0.0f, FALSE, FALSE, FALSE);
    g_activeFlightDict = *dict;
    g_activeFlightAnim = *anim;
}

int FlightMode()
{
    return g_flightMode;
}

float FlightSpeed()
{
    Ped ped = PLAYER::PLAYER_PED_ID();
    if (!ENTITY::DOES_ENTITY_EXIST(ped)) return 0.0f;
    return Len(ToV3(ENTITY::GET_ENTITY_VELOCITY(ped)));
}

static void FinishLanding(Ped ped, float impactSpeed)
{
    ResetFlightCameraEffects();
    V3 p = EntityPos(ped);
    ENTITY::SET_ENTITY_VELOCITY(ped, 0.0f, 0.0f, 0.0f);
    ENTITY::SET_ENTITY_HAS_GRAVITY(ped, TRUE);

    // Невидимый нативный взрыв даёт импульс/толчок без огненного спрайта.
    // Видимый эффект посадки — только пыль.
    if (impactSpeed >= cfg.shockMinSpeed)
    {
        Explosion(p, cfg.shockExplosionType, 0.0f, false, true,
                  cfg.shockCameraShake);
        PushAround(ped, p, cfg.shockRadius, cfg.shockForce,
                   { 0, 0, 0 }, cfg.shockLift / (std::max)(1.0f, cfg.shockForce), 0.8f);
        CamShake("LARGE_EXPLOSION_SHAKE", cfg.shockCameraShake);

        Ptfx("core", "ent_dst_dust", p + V3{0, 0, 0.05f}, 3.2f);
        for (int n = 0; n < 12; ++n)
        {
            float a = 6.2831853f * n / 12.0f;
            float r = 1.2f + (cfg.shockRadius * 0.35f) * (0.35f + Rand01() * 0.65f);
            V3 dust = p + V3{ cosf(a) * r, sinf(a) * r, 0.08f };
            Ptfx("core", "ent_dst_dust", dust, 1.4f + Rand01() * 1.2f);
        }
    }

    StopFlightAnimation(ped);
    g_flightMode = 0;
    g_landing = false;
    g_shiftTapArmed = false;
    g_superboostLatched = false;
    g_wasSupersonic = false;
    g_hasBrokenSoundBarrier = false;
    PostFxStop(cfg.supersonicPostFx);
    SfxLoop("flight_loop", false, cfg.sndFlight);
}

void FlightStop(Ped ped)
{
    ResetFlightCameraEffects();
    if (g_flightMode == 0 && !g_landing) return;
    StopFlightAnimation(ped);
    ENTITY::SET_ENTITY_HAS_GRAVITY(ped, TRUE);
    ENTITY::SET_ENTITY_VELOCITY(ped, 0.0f, 0.0f, 0.0f);
    g_flightMode = 0;
    g_landing = false;
    g_shiftTapArmed = false;
    g_superboostLatched = false;
    g_wasSupersonic = false;
    g_hasBrokenSoundBarrier = false;
    PostFxStop(cfg.supersonicPostFx);
    SfxLoop("flight_loop", false, cfg.sndFlight);
}

// Detect a descending approach and finish it as either a soft landing or a Ground Smash.
static bool CheckGroundLandingOrSmash(Ped ped, const V3& currentVel)
{
    const float height = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped);
    const float verticalSpeed = currentVel.z;
    if (height > 1.35f || verticalSpeed >= -1.5f)
        return false;

    const V3 pos = EntityPos(ped);
    // Height-above-ground is robust on uneven terrain and avoids a failed
    // GET_GROUND_Z query leaving the player at an invalid coordinate.
    const float groundZ = pos.z - height;
    const float totalSpeed = Len(currentVel);
    const bool hardImpact = verticalSpeed < -35.0f || totalSpeed > 65.0f;

    ResetFlightCameraEffects();
    StopFlightAnimation(ped);
    g_flightMode = 0;
    g_landing = false;
    g_shiftTapArmed = false;
    g_superboostLatched = false;
    g_wasSupersonic = false;
    g_hasBrokenSoundBarrier = false;
    PostFxStop(cfg.supersonicPostFx);
    SfxLoop("flight_loop", false, cfg.sndFlight);

    ENTITY::SET_ENTITY_HAS_GRAVITY(ped, TRUE);
    ENTITY::SET_ENTITY_COLLISION(ped, TRUE, TRUE);
    V3 rotation = ToV3(ENTITY::GET_ENTITY_ROTATION(ped, 2));
    ENTITY::SET_ENTITY_ROTATION(ped, 0.0f, 0.0f, rotation.z, 2, TRUE);
    ENTITY::SET_ENTITY_COORDS_NO_OFFSET(ped, pos.x, pos.y, groundZ + 0.95f,
                                        FALSE, FALSE, FALSE);

    if (hardImpact)
    {
        ENTITY::SET_ENTITY_VELOCITY(ped, 0.0f, 0.0f, 0.0f);
        // Invisible, zero-damage explosion: visual impact is supplied by dust PTFX.
        Explosion({ pos.x, pos.y, groundZ }, 0, 0.0f, false, true, 0.0f);
        EnsurePtfx("core");
        Ptfx("core", "ent_dst_concrete_large",
             { pos.x, pos.y, groundZ + 0.05f }, 3.0f);
        Ptfx("core", "ent_dst_dust",
             { pos.x, pos.y, groundZ + 0.08f }, 2.2f);
        CamShake("LARGE_EXPLOSION_SHAKE", 1.0f);
        ApplySonicBoomShockwave(ped, { pos.x, pos.y, groundZ }, 20.0f, 55.0f);

        const std::string landDict = "move_fall@beastjump";
        if (EnsureAnimDict(landDict))
            AI::TASK_PLAY_ANIM(ped, S(landDict), S("low_land_stand"),
                               8.0f, -4.0f, 1200, 0, 0.0f,
                               FALSE, FALSE, FALSE);
    }
    else
    {
        // Keep some horizontal momentum for a natural transition into running.
        ENTITY::SET_ENTITY_VELOCITY(ped, currentVel.x * 0.45f,
                                    currentVel.y * 0.45f, 0.0f);
    }
    return true;
}

void FlightTick(Ped ped)
{
    // H переключает режим полёта. Полёт остаётся активным до повторного H
    // или завершения автоматической посадки на Ctrl.
    // Не останавливаем полёт по IS_PED_IN_PARACHUTE_FREE_FALL:
    // GTA может продолжать считать персонажа находящимся в свободном падении
    // после старта собственного полёта. Это сбрасывало режим через несколько метров.
    if (PED::IS_PED_IN_ANY_VEHICLE(ped, FALSE))
    {
        FlightStop(ped);
        return;
    }

    if (InputPressed(cfg.flightToggle))
    {
        if (g_flightMode != 0)
        {
            FlightStop(ped);
            return;
        }

        g_flightMode = 1;
        g_landing = false;
        g_shiftTapArmed = false;
        g_superboostLatched = false;
        g_wasSupersonic = false;
        g_hasBrokenSoundBarrier = false;
        g_lastShiftTap = 0;
    }

    if (g_flightMode == 0) return;
    BlockParachuteAndFallState(ped);

    // H включил режим полёта — Супермен зависает на месте.
    // Движение вперёд начинается только при удержании W.
    const bool moveForward = KeyDown('W');

    // Ctrl запускает скоростное автоматическое приземление.
    if (g_flightMode != 0 && !g_landing && InputPressed(cfg.land))
    {
        g_landing = true;
        ResetFlightCameraEffects();
        g_superboostLatched = false;
        StopFlightAnimation(ped);
        PostFxStop(cfg.supersonicPostFx);
        SfxLoop("flight_loop", false, cfg.sndFlight);
        ENTITY::SET_ENTITY_HAS_GRAVITY(ped, TRUE);
    }

    if (g_flightMode == 0) return;

    if (g_landing)
    {
        float dt = FrameTime();
        V3 v = ToV3(ENTITY::GET_ENTITY_VELOCITY(ped));
        float horizontalDamp = (std::max)(0.0f, 1.0f - 0.85f * dt);
        v.x *= horizontalDamp;
        v.y *= horizontalDamp;
        float impactSpeed = (std::max)(Len(v), FlightSpeed());
        v.z = -(std::min)(55.0f, (std::max)(14.0f, impactSpeed * 0.35f));
        ENTITY::SET_ENTITY_HAS_GRAVITY(ped, TRUE);
        ENTITY::SET_ENTITY_COLLISION(ped, TRUE, TRUE);
        ENTITY::SET_ENTITY_VELOCITY(ped, v.x, v.y, v.z);

        if (ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped) <= 1.7f ||
            !ENTITY::IS_ENTITY_IN_AIR(ped))
        {
            FinishLanding(ped, impactSpeed);
        }
        return;
    }

    const bool shift = moveForward && (KeyDown(VK_LSHIFT) || KeyDown(VK_RSHIFT));
    if (moveForward && (KeyPressed(VK_LSHIFT) || KeyPressed(VK_RSHIFT)))
    {
        const DWORD now = Now();
        if (g_shiftTapArmed && now - g_lastShiftTap <= 450)
        {
            g_superboostLatched = true;
            g_shiftTapArmed = false;
        }
        else
        {
            g_lastShiftTap = now;
            g_shiftTapArmed = true;
        }
    }
    if (!moveForward)
    {
        g_superboostLatched = false;
        g_shiftTapArmed = false;
        g_lastShiftTap = 0;
    }

    if (g_superboostLatched && moveForward) g_flightMode = 3;
    else if (shift) g_flightMode = 2;
    else g_flightMode = 1;

    ENTITY::SET_ENTITY_HAS_GRAVITY(ped, FALSE);
    ENTITY::SET_ENTITY_COLLISION(ped, TRUE, TRUE);
    SetFlightAnimation(ped, g_flightMode);

    V3 velocity{0.0f, 0.0f, 0.0f};
    if (moveForward)
    {
        V3 direction = Norm(CamForward());
        const float speed = g_flightMode == 3 ? cfg.supersonicSpeed :
                            (g_flightMode == 2 ? cfg.boostSpeed : cfg.cruiseSpeed);
        velocity = direction * speed;
    }
    ENTITY::SET_ENTITY_VELOCITY(ped, velocity.x, velocity.y, velocity.z);
    UpdateFlightCameraEffects(velocity);

    // Align the complete body orientation with the gameplay camera.
    // GTA rotation order 2 keeps camera pitch/yaw coherent while roll is applied
    // from the camera; heading-only alignment caused the hero to stay upright.
    V3 rotation = CamRot();
    float pitch = Clamp(rotation.x * cfg.pitchScale, -89.0f, 89.0f);
    float roll = Clamp(rotation.y, -cfg.bankAngle, cfg.bankAngle);
    ENTITY::SET_ENTITY_ROTATION(ped, pitch, roll, rotation.z, 2, TRUE);

    // Sound barrier hysteresis: trigger once above 85 m/s, re-arm only
    // after slowing below 65 m/s.
    const float currentSpeed = Len(velocity);
    constexpr float SOUND_BARRIER_THRESHOLD = 85.0f;
    constexpr float SOUND_BARRIER_RESET_THRESHOLD = 65.0f;

    // Request the effect while flying so the asynchronous PTFX load can finish
    // before the one-shot barrier event occurs.
    EnsurePtfx("scr_rcbarry2");

    if (currentSpeed >= SOUND_BARRIER_THRESHOLD &&
        !g_hasBrokenSoundBarrier && cfg.sonicBoom)
    {
        g_hasBrokenSoundBarrier = true;
        const V3 boomPos = EntityPos(ped);

        // White smoky burst, followed by the physical shockwave.
        Ptfx("scr_rcbarry2", "scr_clown_appears", boomPos, 2.5f);
        AUDIO::PLAY_SOUND_FRONTEND(-1, S("Explosion_01"),
                                   S("GTAO_FM_Events_Soundset"), FALSE);
        CAM::SHAKE_GAMEPLAY_CAM(S("SMALL_EXPLOSION_SHAKE"), 0.8f);
        ApplySonicBoomShockwave(ped, boomPos, 25.0f, 45.0f);
    }
    else if (currentSpeed < SOUND_BARRIER_RESET_THRESHOLD)
    {
        g_hasBrokenSoundBarrier = false;
    }
    g_wasSupersonic = (g_flightMode == 3);
    if (g_flightMode == 3)
    {
        if (cfg.supersonicPostFx.size()) PostFxStart(cfg.supersonicPostFx);
    }
    else PostFxStop(cfg.supersonicPostFx);

    SfxLoop("flight_loop", true, cfg.sndFlight);

    // Camera-directed downward flight can finish automatically at ground level.
    if (CheckGroundLandingOrSmash(ped, velocity)) return;
}

void ApplyPassive(Ped ped, Player pl)
{
    // Remove the parachute gadget continuously: GTA can re-grant it after
    // respawn or weapon loadout changes. Also block the deploy control.
    if (cfg.disableParachute)
    {
        WEAPON::REMOVE_WEAPON_FROM_PED(ped, GAMEPLAY::GET_HASH_KEY("GADGET_PARACHUTE"));
        CONTROLS::DISABLE_CONTROL_ACTION(0, 144, TRUE);
    }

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
    FlightStop(ped);
    PLAYER::SET_PLAYER_INVINCIBLE(pl, FALSE);
    ENTITY::SET_ENTITY_INVINCIBLE(ped, FALSE);
    PED::SET_PED_CAN_RAGDOLL(ped, TRUE);
    PED::SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT(ped, TRUE);
    PLAYER::SET_PLAYER_MELEE_WEAPON_DAMAGE_MODIFIER(pl, 1.0f);
    PLAYER::SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER(pl, 1.0f);
    PLAYER::SET_MAX_WANTED_LEVEL(5);
    PED::SET_PED_MOVE_RATE_OVERRIDE(ped, 1.0f);
}
