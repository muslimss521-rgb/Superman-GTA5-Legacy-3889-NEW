// Полёт полностью отключён. Пассивные способности персонажа сохранены.
#include "common.h"

bool g_flying = false;
bool g_supersonic = false;

float FlightSpeed() { return 0.0f; }
void FlightTick(Ped ped, Player pl) { (void)ped; (void)pl; }
void StopFlight(Ped ped) { (void)ped; }
void LandingShockwave(Ped ped, float strength) { (void)ped; (void)strength; }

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
    PLAYER::SET_PLAYER_INVINCIBLE(pl, FALSE);
    ENTITY::SET_ENTITY_INVINCIBLE(ped, FALSE);
    PED::SET_PED_CAN_RAGDOLL(ped, TRUE);
    PED::SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT(ped, TRUE);
    PLAYER::SET_PLAYER_MELEE_WEAPON_DAMAGE_MODIFIER(pl, 1.0f);
    PLAYER::SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER(pl, 1.0f);
    PLAYER::SET_MAX_WANTED_LEVEL(5);
    PED::SET_PED_MOVE_RATE_OVERRIDE(ped, 1.0f);
}
