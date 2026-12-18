// SuperHero V — мод Супермена для GTA V.
// Нативный ASI-плагин на ScriptHookV SDK (без ScriptHookVDotNet).
// Главный цикл: включение/выключение, порядок обновления сил, отладка.

#include "script.h"

bool g_enabled = false;
bool g_debug   = false;

static void DisableAll(Ped ped, Player pl)
{
    StopFlight(ped);
    LasersStop();
    PowersStop(ped);
    VisionStop();
    SoundStopAll();
    RemovePassive(ped, pl);
    PostFxStop(cfg.supersonicPostFx);
}

static void DrawDebug(Ped ped)
{
    char buf[200];
    V3 v = ToV3(ENTITY::GET_ENTITY_VELOCITY(ped));
    snprintf(buf, sizeof(buf), "SuperHero V %s  on:%d fly:%d super:%d anchor:%d laser:%d firing:%d carry:%d bt:%d",
             SHV_VERSION, g_enabled, g_flying, g_supersonic, AnchorActive(ped) ? 1 : 0, g_laserIndex + 1,
             g_laserFiring, IsCarrying(), g_bulletTime);
    DrawText2D(buf, 0.3f, 0.05f, 0.32f, 255, 255, 0, 255);
    snprintf(buf, sizeof(buf), "h:%.1f vz:%.1f speed:%.1f inAir:%d chute:%d freefall:%d pad:%d",
             ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped), v.z, FlightSpeed(), ENTITY::IS_ENTITY_IN_AIR(ped),
             PED::GET_PED_PARACHUTE_STATE(ped), PED::IS_PED_IN_PARACHUTE_FREE_FALL(ped), UsingPad());
    DrawText2D(buf, 0.3f, 0.08f, 0.32f, 255, 255, 0, 255);
}

static void Update()
{
    PollKeys();
    Ped    ped = PLAYER::PLAYER_PED_ID();
    Player pl  = PLAYER::PLAYER_ID();

    if (InputPressed(cfg.debug)) g_debug = !g_debug;
    if (g_debug) DrawDebug(ped);

    if (InputPressed(cfg.toggle))
    {
        g_enabled = !g_enabled;
        if (g_enabled)
        {
            LoadConfig(); // правки в .ini подхватываются без перезапуска игры
            Notify("~b~SuperHero V " SHV_VERSION "~s~: ~g~Супермен");
            Sfx("takeoff", 0.5f);
        }
        else
        {
            DisableAll(ped, pl);
            Notify("~b~SuperHero V~s~: ~r~выключен");
        }
    }
    if (!g_enabled) return;

    if (!ENTITY::DOES_ENTITY_EXIST(ped) || ENTITY::IS_ENTITY_DEAD(ped))
    {
        StopFlight(ped);
        LasersStop();
        return;
    }

    ApplyPassive(ped, pl);
    FlightTick(ped, pl);

    bool inVehicle = PED::IS_PED_IN_ANY_VEHICLE(ped, FALSE);
    if (!inVehicle) LasersTick(ped); else LasersStop();
    PowersTick(ped, pl);
    VisionTick(ped, pl);

    DrawHud(ped);
    if (!inVehicle)
    {
        UI::HIDE_HUD_COMPONENT_THIS_FRAME(14); // стандартный прицел игры
        DrawReticle();
    }
}

static void Preload()
{
    const std::string anims[] = { cfg.anThunder, cfg.anTornado, cfg.anBreath, cfg.anHeat, cfg.anPound, cfg.anLift,
                                  cfg.anCarryIdle, cfg.anCarryWalk, cfg.anCarryRun, cfg.anThrow };
    for (const auto& a : anims) EnsureAnimDict(ParsePowerAnim(a).dict);
    EnsureAnimDict(cfg.flyDict);
    EnsureAnimDict(cfg.hoverDict);
    EnsureAnimDict(cfg.supersonicDict);
    EnsurePtfx("core");
    EnsurePtfx(cfg.fbAsset);
    for (const auto& L : cfg.lasers) EnsurePtfx(L.ptfxAsset);
}

void ScriptMain()
{
    srand(GetTickCount());
    LoadConfig();
    SoundInit(GetConfigModule());
    g_enabled = cfg.startEnabled;
    g_laserIndex = (cfg.defaultLaser >= 1 && cfg.defaultLaser <= 5) ? cfg.defaultLaser - 1 : 0;
    Preload();
    Notify("~b~SuperHero V " SHV_VERSION "~s~ загружен. ~y~F10~s~ — Супермен");

    while (true)
    {
        Update();
        scriptWait(0);
    }
}
