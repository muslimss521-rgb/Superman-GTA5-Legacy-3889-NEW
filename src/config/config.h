#pragma once
// Настройки мода. Имена секций и ключей совпадают с Superman.ini,
// поэтому в SuperHeroV.ini можно переносить значения оттуда как есть.

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <string>

struct Bind
{
    int key = 0;   // Windows Virtual-Key
    int pad = -1;  // индекс контрола GTA для геймпада, -1 — нет
};

struct LaserCfg
{
    std::string name = "Heat Vision";
    int   mode = 0;                 // 0 луч, 1 импульсы, 2 крио
    int   r = 255, g = 40, b = 20;
    int   layers = 4;
    float spread = 0.02f;
    float range = 400.0f;
    float pedDps = 1600.0f;
    float vehDps = 2600.0f;
    float knockback = 0.0f;
    int   explosionType = -1;
    int   explosionIntervalMs = 0;
    int   pulseMs = 0;
    bool  startFires = false;
    int   fireIntervalMs = 0;
    std::string ptfxAsset = "core";
    std::string ptfxName = "bul_carmetal";
    float ptfxScale = 0.5f;
    std::string postFx;
    float cameraShake = 0.4f;
    int   damageMode = 0;           // лазеры наносят урон скриптом, без физических снарядов
    std::string weapon = "WEAPON_UNARMED";
    int   bulletDamage = 0;
    int   spokes = 8;
    float coreWidth = 0.00625f;
    bool  glow = true;
    float glowStep = 0.35f;
    float glowScale = 0.078f;
    int   glowAlpha = 38;
    float eyeSeparation = 0.13f;
    float eyeForward = 0.10f;
    bool  converge = true;
    float convergeDistance = 0.0f;
    float impactGlowScale = 0.22f;
    float muzzleGlowScale = 0.0f;
    std::string effect = "melt";    // none chain incinerate explosive freeze disintegrate emp melt
    float chainRange = 9.0f;
    int   chainTargets = 3;
    float vehDamageMult = 1.0f;
    bool  vehDeform = true;
    bool  vehExplode = false;
    bool  structuralOnly = false;
    float empRadius = 0.0f;
    int   empDurationMs = 15000;
    bool  freezePermanent = false;
    bool  freezeLimbs = false;
    int   meltTimeMs = 900;
    int   igniteAfterMs = 80;
    bool  targetFire = true;
    bool  disintegrate = true;
    float emberScale = 0.35f;
};

struct Config
{
    // [Keys] / [Controller]
    Bind toggle{ VK_F10, -1 }, flightToggle{ 'H', -1 }, fly{ 'W', 32 }, descend{ VK_LCONTROL, 44 }, land{ VK_LCONTROL, -1 },
         supersonic{ VK_LSHIFT, 21 }, heatVision{ 'R', 45 }, freezeBreath{ 'G', 37 }, liftThrow{ 'F', 23 },
         groundPound{ 'B', 26 }, xray{ 'N', 27 }, thunderClap{ 'V', -1 }, tornado{ 'T', -1 },
         superBreath{ 'H', -1 }, bulletTime{ 'Y', -1 }, uppercut{ 'U', -1 }, takedown{ 'Z', 44 },
         lockTarget{ VK_RBUTTON, 25 }, laserCycle{ VK_NUMPAD0, 27 }, telescope{ 'O', -1 },
         hearing{ 'P', -1 }, piledrive{ 'L', -1 }, solarFlare{ VK_F8, -1 }, combatMode{ 'K', -1 },
         debug{ VK_F11, -1 };
    int laserKeys[5] = { VK_NUMPAD1, VK_NUMPAD2, VK_NUMPAD3, VK_NUMPAD4, VK_NUMPAD5 };
    int tapHoldMs = 250;

    // [General]
    bool  startEnabled = false, invincible = true, noRagdoll = true, noWanted = false, infiniteStamina = true;
    bool  showHud = true, notifications = true;
    float hudX = 0.015f, hudY = 0.60f, hudScale = 0.38f;
    bool  disableParachute = true;

    // [Flight]
    float cruiseSpeed = 45.0f, boostSpeed = 90.0f, supersonicSpeed = 170.0f, verticalSpeed = 22.0f;
    float acceleration = 0.06f, hoverDrag = 0.12f, bankAngle = 35.0f, pitchScale = 1.0f;
    bool  sonicBoom = true, sonicCameraShake = true, flyThroughDamage = true, knockPedsInFlight = true;
    float knockRadius = 2.2f, knockMinSpeed = 20.0f;
    std::string hoverDict = "gtaxdev@hover_anim", hoverAnim = "hover_anim";
    std::string flyDict = "gtaxdev@boost_anim", flyAnim = "boost_anim";
    std::string supersonicDict = "gtaxdev@superboost_anim", supersonicAnim = "superboost_anim";
    std::string dropDict = "gtaxdevanim_2", dropAnim = "levitate_idle";
    std::string supersonicPostFx = "RaceTurbo";
    int   animFlags = 1; // loop only; keep flight movement under physics control
    bool  animLock = false, headFix = true;
    float diveSpeed = 70.0f;

    // [Landing]
    float shockMinSpeed = 18.0f, shockRadius = 14.0f, shockForce = 28.0f, shockLift = 12.0f;
    int   shockExplosionType = 5;
    float shockCameraShake = 1.0f;

    // [Jump]
    float jumpPower = 26.0f, jumpForward = 6.0f;

    // [SuperSpeed]
    float sprintMultiplier = 1.49f, speedBoost = 34.0f;

    // [FreezeBreath]
    float fbRange = 16.0f, fbCone = 32.0f;
    int   fbDurationMs = 12000;
    std::string fbAsset = "core", fbName = "ent_sht_extinguisher";
    float fbTintR = 0.55f, fbTintG = 0.85f, fbTintB = 1.0f;
    bool  fbDrawCone = true;
    int   fbConeDensity = 14;
    float fbPuffScale = 0.55f;
    int   fbConeAlpha = 30, fbSmokePuffs = 7, fbSmokeIntervalMs = 45;
    bool  fbExtinguish = true;
    int   fbR = 170, fbG = 225, fbB = 255;

    // [Strength]
    float punchForce = 38.0f, punchLift = 10.0f, vehiclePunchForce = 120.0f;
    float liftRange = 4.5f, throwSpeed = 65.0f;
    float carryX = 0.0f, carryY = 0.9f, carryZ = 1.55f;
    std::string carryDict = "anim@heists@box_carry@", carryAnim = "idle";
    float meleeMultiplier = 50.0f;

    // [XRay]
    float xrayRange = 120.0f;
    std::string xrayPostFx = "ChopVision";
    bool  xrayMarkers = true;

    // [Deflection]
    bool  bulletSparks = true;
    std::string sparkAsset = "core", sparkName = "bul_carmetal";
    float sparkScale = 1.2f;

    // [ThunderClap] [Tornado] [SuperBreath]
    float tcRadius = 18.0f, tcForce = 60.0f, tcLift = 35.0f;
    float tnRadius = 14.0f, tnForce = 35.0f, tnLift = 20.0f, tnSpin = 25.0f;
    float sbRange = 25.0f, sbCone = 30.0f, sbPedForce = 50.0f, sbVehForce = 150.0f;

    // [BulletTime]
    float btScale = 0.2f;
    std::string btPostFx = "DrugsDrivingIn";
    bool  btShowBullets = true;
    float btBulletSpeed = 26.0f, btTrackRadius = 110.0f, btTrailLength = 6.0f, btBulletSize = 0.054f;
    int   btTrailR = 255, btTrailG = 200, btTrailB = 90;
    bool  btPlayerNormal = true;
    float btRateBoost = 1.0f;
    bool  btDeflect = true;
    float btDeflectRadius = 0.75f, btBlowAwaySpeed = 55.0f, btSnipeRange = 45.0f;
    int   btSnipePerSecond = 8;

    // [Reticle]
    bool  reticle = true;
    std::string reticleStyle = "shield";
    float reticleSize = 0.0059f;
    int   reticleR = 255, reticleG = 255, reticleB = 255;

    // [Lasers]
    LaserCfg lasers[5];
    int   defaultLaser = 1;

    // [Telescope] [SuperHearing]
    float tsStartFov = 50.0f, tsMinFov = 2.0f, tsZoomSpeed = 55.0f;
    float hrRadius = 350.0f;
    int   hrRadarZoom = 0;
    bool  hrThroughWalls = true;

    // [SolarFlare]
    bool  sfKillPeds = true, sfDestroyVehicles = true, sfIgnite = true;
    int   sfPedDamage = 2000;
    float sfVehicleDamage = 5000.0f, sfRadius = 60.0f, sfPedForce = 30.0f, sfCameraShake = 1.2f;
    int   sfEmpMs = 20000, sfExplosionType = 19;

    // [Cooldowns]
    bool  cdEnabled = true, cdShowHud = true;
    int   cdMs[8] = { 6000, 4000, 12000, 25000, 2500, 3000, 15000, 0 };

    // [Overheat]
    bool  ohEnabled = true, ohLaserEnabled = false;
    int   ohLaserMax = 5000, ohLaserCool = 4000, ohBreathMax = 6000, ohBreathCool = 3500;

    // [Sound]
    bool  sndEnabled = true;
    std::string sndFolder = "Superman_SFX";
    float sndMaster = 0.85f, sndEffect = 1.0f, sndBeam = 0.8f, sndFlight = 0.5f;

    // [Animations] — "dict|anim|impact_ms"
    std::string anThunder = "anim@arena@celeb@flat@solo@no_props@|angry_clap_a_player_a|520";
    std::string anTornado = "missminuteman_1ig_2|handsup_base|0";
    std::string anBreath = "amb@world_human_muscle_flex@arms_in_front@base|base|0";
    std::string anHeat = "amb@world_human_muscle_flex@arms_at_side@base|base|0";
    std::string anPound = "melee@unarmed@streamed_core|ground_attack_on_spot|380";
    std::string anLift = "anim@heists@load_box|lift_box|700";
    std::string anCarryIdle = "anim@heists@box_carry@|idle|0";
    std::string anCarryWalk = "anim@heists@box_carry@|walk|0";
    std::string anCarryRun = "anim@heists@box_carry@|run|0";
    std::string anThrow = "missfbi4prepp1|_bag_throw_garbage_man|450";
};

extern Config cfg;

void SetModuleHandleForConfig(HMODULE module);
HMODULE GetConfigModule();
void LoadConfig();
