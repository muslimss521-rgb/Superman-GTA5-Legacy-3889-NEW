#include "config.h"
#include <cstdlib>
#include <cstring>

Config cfg;

static HMODULE     g_module = nullptr;
static std::string g_iniPath;

void SetModuleHandleForConfig(HMODULE module) { g_module = module; }
HMODULE GetConfigModule() { return g_module; }

static std::string Trim(const std::string& s)
{
    const char* ws = " \t\r\n";
    size_t b = s.find_first_not_of(ws);
    if (b == std::string::npos) return "";
    size_t e = s.find_last_not_of(ws);
    return s.substr(b, e - b + 1);
}

// Значение без комментария после ';'. Пустая строка — ключа нет.
static std::string Raw(const char* sec, const char* key)
{
    char buf[2048] = {};
    GetPrivateProfileStringA(sec, key, "\x01", buf, sizeof(buf), g_iniPath.c_str());
    if (buf[0] == '\x01') return "\x01";
    std::string s(buf);
    size_t c = s.find(';');
    if (c != std::string::npos) s = s.substr(0, c);
    return Trim(s);
}

static void Str(const char* sec, const char* key, std::string& v)
{
    std::string s = Raw(sec, key);
    if (s != "\x01") v = s; // пустое значение тоже допустимо (например, PostFx = )
}
static void Int(const char* sec, const char* key, int& v)
{
    std::string s = Raw(sec, key);
    if (s != "\x01" && !s.empty()) v = (int)strtol(s.c_str(), nullptr, 0);
}
static void Flt(const char* sec, const char* key, float& v)
{
    std::string s = Raw(sec, key);
    if (s != "\x01" && !s.empty()) v = (float)atof(s.c_str());
}
static void Bool(const char* sec, const char* key, bool& v)
{
    std::string s = Raw(sec, key);
    if (s == "\x01" || s.empty()) return;
    for (auto& ch : s) ch = (char)tolower(ch);
    v = (s == "1" || s == "true" || s == "yes" || s == "on");
}
static void Key(const char* name, Bind& b)
{
    Int("Keys", name, b.key);
    Int("Controller", name, b.pad);
}

static void LaserDefaults()
{
    LaserCfg* L = cfg.lasers;
    L[0] = LaserCfg(); // Heat Vision — значения по умолчанию в структуре

    L[1] = LaserCfg();
    L[1].name = "Plasma Arc"; L[1].r = 40; L[1].g = 210; L[1].b = 255; L[1].spread = 0.0275f; L[1].range = 300;
    L[1].pedDps = 250; L[1].vehDps = 1600; L[1].knockback = 14; L[1].explosionType = -1; L[1].explosionIntervalMs = 0;
    L[1].ptfxScale = 2.5f; L[1].postFx = ""; L[1].cameraShake = 0.6f; L[1].weapon = "WEAPON_RAILGUN"; L[1].bulletDamage = 0;
    L[1].spokes = 10; L[1].coreWidth = 0.00875f; L[1].impactGlowScale = 0.20f; L[1].effect = "chain";
    L[1].vehDamageMult = 2.2f; L[1].vehExplode = false; L[1].structuralOnly = false;

    L[2] = LaserCfg();
    L[2].name = "Solar Flare"; L[2].r = 255; L[2].g = 200; L[2].b = 50; L[2].layers = 5; L[2].spread = 0.0375f; L[2].range = 250;
    L[2].pedDps = 900; L[2].vehDps = 3000; L[2].knockback = 6; L[2].explosionType = -1; L[2].explosionIntervalMs = 0;
    L[2].ptfxName = "exp_grd_flare"; L[2].ptfxScale = 2.0f; L[2].postFx = "Rampage"; L[2].cameraShake = 0.9f;
    L[2].weapon = "WEAPON_UNARMED"; L[2].bulletDamage = 0; L[2].spokes = 11; L[2].coreWidth = 0.0125f;
    L[2].impactGlowScale = 0.30f; L[2].effect = "emp"; L[2].vehDamageMult = 4.0f; L[2].vehExplode = false;
    L[2].structuralOnly = false; L[2].empRadius = 18.0f; L[2].empDurationMs = 20000;

    L[3] = LaserCfg();
    L[3].name = "Pulse Cannon"; L[3].mode = 1; L[3].r = 200; L[3].g = 70; L[3].b = 255; L[3].spread = 0.0225f; L[3].range = 500;
    L[3].pedDps = 0; L[3].vehDps = 0; L[3].explosionType = -1; L[3].pulseMs = 320; L[3].ptfxName = "ent_dst_gen_gobstop";
    L[3].ptfxScale = 1.0f; L[3].postFx = ""; L[3].cameraShake = 1.2f; L[3].weapon = "WEAPON_UNARMED"; L[3].bulletDamage = 0;
    L[3].coreWidth = 0.0075f; L[3].impactGlowScale = 0.35f; L[3].effect = "none"; L[3].vehDamageMult = 5.0f;
    L[3].vehExplode = false; L[3].structuralOnly = false;

    L[4] = LaserCfg();
    L[4].name = "Cryo Beam"; L[4].mode = 2; L[4].r = 190; L[4].g = 235; L[4].b = 255; L[4].spread = 0.025f; L[4].range = 200;
    L[4].pedDps = 0; L[4].vehDps = 0; L[4].ptfxName = "exp_grd_bzgas_smoke"; L[4].ptfxScale = 0.7f; L[4].postFx = "";
    L[4].cameraShake = 0.2f; L[4].damageMode = 0; L[4].weapon = "WEAPON_UNARMED"; L[4].bulletDamage = 0;
    L[4].coreWidth = 0.0075f; L[4].impactGlowScale = 0.18f; L[4].effect = "freeze"; L[4].vehDamageMult = 0.5f;
    L[4].vehDeform = false; L[4].vehExplode = false; L[4].structuralOnly = false; L[4].freezePermanent = true; L[4].freezeLimbs = true;
}

static void LoadLaser(int i)
{
    char sec[16];
    snprintf(sec, sizeof(sec), "Laser%d", i + 1);
    LaserCfg& L = cfg.lasers[i];
    Str(sec, "Name", L.name);            Int(sec, "Mode", L.mode);
    Int(sec, "ColorR", L.r);             Int(sec, "ColorG", L.g);           Int(sec, "ColorB", L.b);
    Int(sec, "Layers", L.layers);        Flt(sec, "Spread", L.spread);      Flt(sec, "Range", L.range);
    Flt(sec, "PedDamagePerSecond", L.pedDps);      Flt(sec, "VehicleDamagePerSecond", L.vehDps);
    Flt(sec, "Knockback", L.knockback);  Int(sec, "ExplosionType", L.explosionType);
    Int(sec, "ExplosionIntervalMs", L.explosionIntervalMs);  Int(sec, "PulseMs", L.pulseMs);
    Bool(sec, "StartFires", L.startFires);  Int(sec, "FireIntervalMs", L.fireIntervalMs);
    Str(sec, "PtfxAsset", L.ptfxAsset);  Str(sec, "PtfxName", L.ptfxName);  Flt(sec, "PtfxScale", L.ptfxScale);
    Str(sec, "PostFx", L.postFx);        Flt(sec, "CameraShake", L.cameraShake);
    Int(sec, "DamageMode", L.damageMode); Str(sec, "Weapon", L.weapon);     Int(sec, "BulletDamage", L.bulletDamage);
    Int(sec, "Spokes", L.spokes);        Flt(sec, "CoreWidth", L.coreWidth); Bool(sec, "Glow", L.glow);
    Flt(sec, "GlowStep", L.glowStep);    Flt(sec, "GlowScale", L.glowScale); Int(sec, "GlowAlpha", L.glowAlpha);
    Flt(sec, "EyeSeparation", L.eyeSeparation);  Flt(sec, "EyeForward", L.eyeForward);
    Bool(sec, "Converge", L.converge);   Flt(sec, "ConvergeDistance", L.convergeDistance);
    Flt(sec, "ImpactGlowScale", L.impactGlowScale);  Flt(sec, "MuzzleGlowScale", L.muzzleGlowScale);
    Str(sec, "Effect", L.effect);        Flt(sec, "ChainRange", L.chainRange); Int(sec, "ChainTargets", L.chainTargets);
    Flt(sec, "VehicleDamageMult", L.vehDamageMult);  Bool(sec, "VehicleDeform", L.vehDeform);
    Bool(sec, "VehicleExplode", L.vehExplode);       Bool(sec, "StructuralOnly", L.structuralOnly);
    Flt(sec, "EmpRadius", L.empRadius);  Int(sec, "EmpDurationMs", L.empDurationMs);
    Bool(sec, "FreezePermanent", L.freezePermanent); Bool(sec, "FreezeLimbs", L.freezeLimbs);
    Int(sec, "MeltTimeMs", L.meltTimeMs); Int(sec, "IgniteAfterMs", L.igniteAfterMs);
    Bool(sec, "TargetFire", L.targetFire); Bool(sec, "Disintegrate", L.disintegrate); Flt(sec, "EmberScale", L.emberScale);
    for (auto& ch : L.effect) ch = (char)tolower(ch);
}

void LoadConfig()
{
    char path[MAX_PATH] = {};
    GetModuleFileNameA(g_module, path, MAX_PATH);
    g_iniPath = path;
    size_t dot = g_iniPath.find_last_of('.');
    if (dot != std::string::npos) g_iniPath = g_iniPath.substr(0, dot);
    g_iniPath += ".ini";

    cfg = Config();
    LaserDefaults();

    Key("Toggle", cfg.toggle);        Key("FlightToggle", cfg.flightToggle); Key("Fly", cfg.fly);               Key("Descend", cfg.descend);
    Key("Land", cfg.land);            Key("Supersonic", cfg.supersonic); Key("HeatVision", cfg.heatVision);
    Key("FreezeBreath", cfg.freezeBreath); Key("LiftThrow", cfg.liftThrow); Key("GroundPound", cfg.groundPound);
    Key("XRayVision", cfg.xray);      Key("ThunderClap", cfg.thunderClap); Key("TornadoSpin", cfg.tornado);
    Key("SuperBreath", cfg.superBreath); Key("BulletTime", cfg.bulletTime); Key("UppercutLaunch", cfg.uppercut);
    Key("Takedown", cfg.takedown);    Key("LockTarget", cfg.lockTarget); Key("LaserCycle", cfg.laserCycle);
    Key("Telescope", cfg.telescope);  Key("SuperHearing", cfg.hearing);  Key("Piledrive", cfg.piledrive);
    Key("SolarFlare", cfg.solarFlare); Key("CombatMode", cfg.combatMode); Key("Debug", cfg.debug);
    for (int i = 0; i < 5; ++i)
    {
        char k[8]; snprintf(k, sizeof(k), "Laser%d", i + 1);
        Int("Keys", k, cfg.laserKeys[i]);
    }
    Int("Keys", "TapHoldMs", cfg.tapHoldMs);

    Bool("General", "StartEnabled", cfg.startEnabled);   Bool("General", "Invincible", cfg.invincible);
    Bool("General", "NoRagdoll", cfg.noRagdoll);         Bool("General", "NoWantedLevel", cfg.noWanted);
    Bool("General", "InfiniteStamina", cfg.infiniteStamina); Bool("General", "ShowHud", cfg.showHud);
    Bool("General", "Notifications", cfg.notifications); Flt("General", "HudX", cfg.hudX);
    Flt("General", "HudY", cfg.hudY);                    Flt("General", "HudScale", cfg.hudScale);
    Bool("General", "DisableParachute", cfg.disableParachute);

    const char* F = "Flight";
    Flt(F, "CruiseSpeed", cfg.cruiseSpeed);     Flt(F, "BoostSpeed", cfg.boostSpeed);
    Flt(F, "SupersonicSpeed", cfg.supersonicSpeed);
    Flt(F, "VerticalSpeed", cfg.verticalSpeed); Flt(F, "Acceleration", cfg.acceleration);
    Flt(F, "HoverDrag", cfg.hoverDrag);         Flt(F, "BankAngle", cfg.bankAngle);
    Flt(F, "PitchScale", cfg.pitchScale);       Bool(F, "SonicBoom", cfg.sonicBoom);
    Bool(F, "SonicCameraShake", cfg.sonicCameraShake); Bool(F, "FlyThroughDamage", cfg.flyThroughDamage);
    Bool(F, "KnockPedsInFlight", cfg.knockPedsInFlight); Flt(F, "FlightKnockRadius", cfg.knockRadius);
    Flt(F, "FlightKnockMinSpeed", cfg.knockMinSpeed);
    Str(F, "HoverDict", cfg.hoverDict);   Str(F, "HoverAnim", cfg.hoverAnim);
    Str(F, "FlyDict", cfg.flyDict);       Str(F, "FlyAnim", cfg.flyAnim);
    Str(F, "SupersonicDict", cfg.supersonicDict); Str(F, "SupersonicAnim", cfg.supersonicAnim);
    Str(F, "DropDict", cfg.dropDict);     Str(F, "DropAnim", cfg.dropAnim);
    Str(F, "SupersonicPostFx", cfg.supersonicPostFx);
    Int(F, "AnimFlags", cfg.animFlags);   Bool(F, "AnimLock", cfg.animLock);  Bool(F, "HeadFix", cfg.headFix);
    Flt(F, "DiveSpeed", cfg.diveSpeed);

    const char* La = "Landing";
    Flt(La, "ShockwaveMinSpeed", cfg.shockMinSpeed); Flt(La, "ShockRadius", cfg.shockRadius);
    Flt(La, "ShockForce", cfg.shockForce);           Flt(La, "ShockLift", cfg.shockLift);
    Int(La, "ShockExplosionType", cfg.shockExplosionType); Flt(La, "ShockCameraShake", cfg.shockCameraShake);

    Flt("Jump", "JumpPower", cfg.jumpPower);   Flt("Jump", "JumpForward", cfg.jumpForward);
    Flt("SuperSpeed", "SprintMultiplier", cfg.sprintMultiplier); Flt("SuperSpeed", "SpeedBoost", cfg.speedBoost);

    const char* FB = "FreezeBreath";
    Flt(FB, "Range", cfg.fbRange);  Flt(FB, "ConeAngle", cfg.fbCone);  Int(FB, "FreezeDurationMs", cfg.fbDurationMs);
    Str(FB, "PtfxAsset", cfg.fbAsset); Str(FB, "PtfxName", cfg.fbName);
    Flt(FB, "TintR", cfg.fbTintR);  Flt(FB, "TintG", cfg.fbTintG);    Flt(FB, "TintB", cfg.fbTintB);
    Bool(FB, "DrawCone", cfg.fbDrawCone); Int(FB, "ConeDensity", cfg.fbConeDensity); Flt(FB, "PuffScale", cfg.fbPuffScale);
    Int(FB, "ConeAlpha", cfg.fbConeAlpha); Int(FB, "SmokePuffs", cfg.fbSmokePuffs); Int(FB, "SmokeIntervalMs", cfg.fbSmokeIntervalMs);
    Bool(FB, "ExtinguishFires", cfg.fbExtinguish);
    Int(FB, "ColorR", cfg.fbR); Int(FB, "ColorG", cfg.fbG); Int(FB, "ColorB", cfg.fbB);

    const char* St = "Strength";
    Flt(St, "PunchForce", cfg.punchForce);  Flt(St, "PunchLift", cfg.punchLift);  Flt(St, "VehiclePunchForce", cfg.vehiclePunchForce);
    Flt(St, "LiftRange", cfg.liftRange);    Flt(St, "ThrowSpeed", cfg.throwSpeed);
    Flt(St, "CarryOffsetX", cfg.carryX);    Flt(St, "CarryOffsetY", cfg.carryY);  Flt(St, "CarryOffsetZ", cfg.carryZ);
    Str(St, "CarryDict", cfg.carryDict);    Str(St, "CarryAnim", cfg.carryAnim);  Flt(St, "MeleeMultiplier", cfg.meleeMultiplier);

    Flt("XRay", "Range", cfg.xrayRange); Str("XRay", "PostFx", cfg.xrayPostFx); Bool("XRay", "Markers", cfg.xrayMarkers);

    Bool("Deflection", "BulletSparks", cfg.bulletSparks); Str("Deflection", "SparkAsset", cfg.sparkAsset);
    Str("Deflection", "SparkName", cfg.sparkName);        Flt("Deflection", "SparkScale", cfg.sparkScale);

    Flt("ThunderClap", "Radius", cfg.tcRadius); Flt("ThunderClap", "Force", cfg.tcForce); Flt("ThunderClap", "Lift", cfg.tcLift);
    Flt("Tornado", "Radius", cfg.tnRadius); Flt("Tornado", "Force", cfg.tnForce); Flt("Tornado", "Lift", cfg.tnLift);
    Flt("Tornado", "SpinRate", cfg.tnSpin);
    Flt("SuperBreath", "Range", cfg.sbRange); Flt("SuperBreath", "ConeAngle", cfg.sbCone);
    Flt("SuperBreath", "PedForce", cfg.sbPedForce); Flt("SuperBreath", "VehicleForce", cfg.sbVehForce);

    const char* BT = "BulletTime";
    Flt(BT, "TimeScale", cfg.btScale);  Str(BT, "PostFx", cfg.btPostFx);  Bool(BT, "ShowBullets", cfg.btShowBullets);
    Flt(BT, "BulletSpeed", cfg.btBulletSpeed); Flt(BT, "TrackRadius", cfg.btTrackRadius);
    Flt(BT, "TrailLength", cfg.btTrailLength); Flt(BT, "BulletSize", cfg.btBulletSize);
    Int(BT, "TrailR", cfg.btTrailR); Int(BT, "TrailG", cfg.btTrailG); Int(BT, "TrailB", cfg.btTrailB);
    Bool(BT, "PlayerMovesNormally", cfg.btPlayerNormal); Flt(BT, "PlayerRateBoost", cfg.btRateBoost);
    Bool(BT, "DeflectOnContact", cfg.btDeflect); Flt(BT, "DeflectRadius", cfg.btDeflectRadius);
    Flt(BT, "BlowAwaySpeed", cfg.btBlowAwaySpeed); Flt(BT, "LaserSnipeRange", cfg.btSnipeRange);
    Int(BT, "LaserSnipePerSecond", cfg.btSnipePerSecond);

    Bool("Reticle", "Enabled", cfg.reticle); Str("Reticle", "Style", cfg.reticleStyle);
    Flt("Reticle", "Size", cfg.reticleSize);
    Int("Reticle", "ColorR", cfg.reticleR); Int("Reticle", "ColorG", cfg.reticleG); Int("Reticle", "ColorB", cfg.reticleB);
    for (auto& ch : cfg.reticleStyle) ch = (char)tolower(ch);

    for (int i = 0; i < 5; ++i) LoadLaser(i);
    Int("Lasers", "Default", cfg.defaultLaser);

    Flt("Telescope", "StartFov", cfg.tsStartFov); Flt("Telescope", "MinFov", cfg.tsMinFov); Flt("Telescope", "ZoomSpeed", cfg.tsZoomSpeed);
    Flt("SuperHearing", "Radius", cfg.hrRadius); Int("SuperHearing", "RadarZoom", cfg.hrRadarZoom);
    Bool("SuperHearing", "HighlightThroughWalls", cfg.hrThroughWalls);

    const char* SF = "SolarFlare";
    Bool(SF, "KillPeds", cfg.sfKillPeds); Int(SF, "PedDamage", cfg.sfPedDamage); Bool(SF, "DestroyVehicles", cfg.sfDestroyVehicles);
    Flt(SF, "VehicleDamage", cfg.sfVehicleDamage); Bool(SF, "Ignite", cfg.sfIgnite); Flt(SF, "Radius", cfg.sfRadius);
    Flt(SF, "PedForce", cfg.sfPedForce); Int(SF, "EmpDurationMs", cfg.sfEmpMs); Int(SF, "ExplosionType", cfg.sfExplosionType);
    Flt(SF, "CameraShake", cfg.sfCameraShake);

    Bool("Cooldowns", "Enabled", cfg.cdEnabled); Bool("Cooldowns", "ShowHud", cfg.cdShowHud);
    const char* cdNames[8] = { "ThunderClapMs", "GroundPoundMs", "PiledriveMs", "SolarFlareMs", "TakedownMs", "UppercutMs", "BulletTimeMs", "SuperJumpMs" };
    for (int i = 0; i < 8; ++i) Int("Cooldowns", cdNames[i], cfg.cdMs[i]);

    Bool("Overheat", "Enabled", cfg.ohEnabled); Bool("Overheat", "LaserEnabled", cfg.ohLaserEnabled); Int("Overheat", "LaserMaxMs", cfg.ohLaserMax);
    Int("Overheat", "LaserCooldownMs", cfg.ohLaserCool); Int("Overheat", "BreathMaxMs", cfg.ohBreathMax);
    Int("Overheat", "BreathCooldownMs", cfg.ohBreathCool);

    Bool("Sound", "Enabled", cfg.sndEnabled); Str("Sound", "Folder", cfg.sndFolder);
    Flt("Sound", "MasterVolume", cfg.sndMaster); Flt("Sound", "EffectVolume", cfg.sndEffect);
    Flt("Sound", "BeamVolume", cfg.sndBeam);     Flt("Sound", "FlightVolume", cfg.sndFlight);

    const char* A = "Animations";
    Str(A, "ThunderClap", cfg.anThunder); Str(A, "Tornado", cfg.anTornado); Str(A, "Breath", cfg.anBreath);
    Str(A, "HeatVision", cfg.anHeat);     Str(A, "GroundPound", cfg.anPound); Str(A, "Lift", cfg.anLift);
    Str(A, "CarryIdle", cfg.anCarryIdle); Str(A, "CarryWalk", cfg.anCarryWalk); Str(A, "CarryRun", cfg.anCarryRun);
    Str(A, "Throw", cfg.anThrow);
}
