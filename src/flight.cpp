#include "common.h"

// Three flight states: W = hover/cruise, W+Shift = boost,
// double-tap Shift while W is held = superboost.
static int g_flightMode = 0;
static DWORD g_lastShiftTap = 0;
static DWORD g_lastForwardAt = 0;
static bool g_shiftTapArmed = false;
static std::string g_activeFlightDict;
static std::string g_activeFlightAnim;

static void StopFlightAnimation(Ped ped)
{
    if (!g_activeFlightDict.empty() && !g_activeFlightAnim.empty())
        AI::STOP_ANIM_TASK(ped, S(g_activeFlightDict), S(g_activeFlightAnim), 2.0f);
    g_activeFlightDict.clear();
    g_activeFlightAnim.clear();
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

void FlightStop(Ped ped)
{
    if (g_flightMode == 0) return;
    StopFlightAnimation(ped);
    ENTITY::SET_ENTITY_HAS_GRAVITY(ped, TRUE);
    ENTITY::SET_ENTITY_VELOCITY(ped, 0.0f, 0.0f, 0.0f);
    g_flightMode = 0;
    g_shiftTapArmed = false;
    PostFxStop(cfg.supersonicPostFx);
    SfxLoop("flight_loop", false, cfg.sndFlight);
}

void FlightTick(Ped ped)
{
    const bool forward = InputDown(cfg.fly);
    const bool shift = KeyDown(VK_LSHIFT) || KeyDown(VK_RSHIFT);
    if (forward) g_lastForwardAt = Now();
    if (PED::IS_PED_IN_ANY_VEHICLE(ped, FALSE) || PED::IS_PED_IN_PARACHUTE_FREE_FALL(ped))
    {
        FlightStop(ped);
        return;
    }

    // Короткий запас времени защищает от единичного пропуска опроса клавиши.
    // Полёт по-прежнему прекращается, если клавиша полёта действительно отпущена.
    if (!forward && (g_flightMode == 0 || Now() - g_lastForwardAt > 180))
    {
        FlightStop(ped);
        return;
    }

    if (KeyPressed(VK_LSHIFT) || KeyPressed(VK_RSHIFT))
    {
        DWORD now = Now();
        if (g_shiftTapArmed && now - g_lastShiftTap <= 450)
        {
            g_flightMode = 3;
            g_shiftTapArmed = false;
        }
        else
        {
            g_lastShiftTap = now;
            g_shiftTapArmed = true;
        }
    }

    if (!shift) g_flightMode = 1;
    else if (g_flightMode != 3) g_flightMode = 2;

    if (g_flightMode == 0) g_flightMode = shift ? 2 : 1;

    ENTITY::SET_ENTITY_HAS_GRAVITY(ped, FALSE);
    ENTITY::SET_ENTITY_COLLISION(ped, TRUE, TRUE);
    SetFlightAnimation(ped, g_flightMode);

    V3 direction = Norm(CamForward());
    const float speed = g_flightMode == 3 ? cfg.supersonicSpeed :
                        (g_flightMode == 2 ? cfg.boostSpeed : cfg.cruiseSpeed);
    V3 velocity = direction * speed;
    ENTITY::SET_ENTITY_VELOCITY(ped, velocity.x, velocity.y, velocity.z);

    V3 rotation = CamRot();
    ENTITY::SET_ENTITY_HEADING(ped, rotation.z);
    if (g_flightMode == 3)
    {
        if (cfg.supersonicPostFx.size()) PostFxStart(cfg.supersonicPostFx);
    }
    else PostFxStop(cfg.supersonicPostFx);

    SfxLoop("flight_loop", true, cfg.sndFlight);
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
