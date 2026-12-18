#include "config.h"
#include <cstdlib>

Config cfg;

static HMODULE     g_module = nullptr;
static std::string g_iniPath;

void SetModuleHandleForConfig(HMODULE module)
{
    g_module = module;
}

static std::string Trim(const std::string& s)
{
    const char* ws = " \t\r\n";
    size_t b = s.find_first_not_of(ws);
    if (b == std::string::npos) return "";
    size_t e = s.find_last_not_of(ws);
    return s.substr(b, e - b + 1);
}

static std::string IniStr(const char* section, const char* key, const std::string& def)
{
    char buf[256] = {};
    GetPrivateProfileStringA(section, key, def.c_str(), buf, sizeof(buf), g_iniPath.c_str());
    std::string s(buf);
    size_t c = s.find(';');
    if (c != std::string::npos) s = s.substr(0, c);
    s = Trim(s);
    return s.empty() ? def : s;
}

static int IniInt(const char* section, const char* key, int def)
{
    std::string s = IniStr(section, key, "");
    if (s.empty()) return def;
    // strtol с базой 0 понимает и 72, и 0x48
    return (int)strtol(s.c_str(), nullptr, 0);
}

static float IniFloat(const char* section, const char* key, float def)
{
    std::string s = IniStr(section, key, "");
    if (s.empty()) return def;
    return (float)atof(s.c_str());
}

static bool IniBool(const char* section, const char* key, bool def)
{
    return IniInt(section, key, def ? 1 : 0) != 0;
}

void LoadConfig()
{
    char path[MAX_PATH] = {};
    GetModuleFileNameA(g_module, path, MAX_PATH);
    g_iniPath = path;
    size_t dot = g_iniPath.find_last_of('.');
    if (dot != std::string::npos) g_iniPath = g_iniPath.substr(0, dot);
    g_iniPath += ".ini";

    Config d; // значения по умолчанию

    cfg.enabledOnStart = IniBool("General", "EnabledOnStart", d.enabledOnStart);
    cfg.keyToggleMod   = IniInt ("General", "ToggleModKey",   d.keyToggleMod);
    cfg.keyDebug       = IniInt ("General", "DebugKey",       d.keyDebug);

    cfg.keyFly         = IniInt("Keys", "Fly",          d.keyFly);
    cfg.keyAscend      = IniInt("Keys", "Ascend",       d.keyAscend);
    cfg.keyDescend     = IniInt("Keys", "Descend",      d.keyDescend);
    cfg.keyBoost       = IniInt("Keys", "Boost",        d.keyBoost);
    cfg.keyHeatVision  = IniInt("Keys", "HeatVision",   d.keyHeatVision);
    cfg.keyGroundPound = IniInt("Keys", "GroundPound",  d.keyGroundPound);
    cfg.keyThrow       = IniInt("Keys", "ThrowVehicle", d.keyThrow);

    cfg.flySpeed      = IniFloat("Flight", "Speed",         d.flySpeed);
    cfg.boostSpeed    = IniFloat("Flight", "BoostSpeed",    d.boostSpeed);
    cfg.verticalSpeed = IniFloat("Flight", "VerticalSpeed", d.verticalSpeed);
    cfg.acceleration  = IniFloat("Flight", "Acceleration",  d.acceleration);
    cfg.diveSpeed     = IniFloat("Flight", "DiveSpeed",     d.diveSpeed);

    cfg.superRun        = IniBool ("Powers", "SuperRun",        d.superRun);
    cfg.superRunSpeed   = IniFloat("Powers", "SuperRunSpeed",   d.superRunSpeed);
    cfg.superJump       = IniBool ("Powers", "SuperJump",       d.superJump);
    cfg.meleeMultiplier = IniFloat("Powers", "MeleeMultiplier", d.meleeMultiplier);
    cfg.punchForce      = IniFloat("Powers", "PunchForce",      d.punchForce);
    cfg.throwSpeed      = IniFloat("Powers", "ThrowSpeed",      d.throwSpeed);
    cfg.shockwaveRadius = IniFloat("Powers", "ShockwaveRadius", d.shockwaveRadius);
    cfg.shockwaveForce  = IniFloat("Powers", "ShockwaveForce",  d.shockwaveForce);
    cfg.ramForce        = IniFloat("Powers", "RamForce",        d.ramForce);

    cfg.heatWeapon   = IniStr  ("HeatVision", "Weapon",   d.heatWeapon);
    cfg.heatDamage   = IniInt  ("HeatVision", "Damage",   d.heatDamage);
    cfg.heatRange    = IniFloat("HeatVision", "Range",    d.heatRange);
    cfg.heatInterval = IniInt  ("HeatVision", "Interval", d.heatInterval);
    cfg.heatWidth        = IniFloat("HeatVision", "BeamWidth",      d.heatWidth);
    cfg.heatR            = IniInt  ("HeatVision", "ColorR",         d.heatR);
    cfg.heatG            = IniInt  ("HeatVision", "ColorG",         d.heatG);
    cfg.heatB            = IniInt  ("HeatVision", "ColorB",         d.heatB);
    cfg.heatIgnitePed    = IniFloat("HeatVision", "IgnitePedAfter", d.heatIgnitePed);
    cfg.heatExplodeCar   = IniFloat("HeatVision", "ExplodeCarAfter",d.heatExplodeCar);
    cfg.heatFireOnGround = IniBool ("HeatVision", "FireOnSurfaces", d.heatFireOnGround);
    cfg.heatIgniteGround = IniFloat("HeatVision", "FireAfter",      d.heatIgniteGround);
    cfg.heatFxAsset      = IniStr  ("HeatVision", "SparksAsset",    d.heatFxAsset);
    cfg.heatFxName       = IniStr  ("HeatVision", "SparksEffect",   d.heatFxName);
    cfg.heatFxScale      = IniFloat("HeatVision", "SparksScale",    d.heatFxScale);

    cfg.animDict  = IniStr("Animations", "Dict",      d.animDict);
    cfg.flyAnim   = IniStr("Animations", "FlyAnim",   d.flyAnim);
    cfg.boostAnim = IniStr("Animations", "BoostAnim", d.boostAnim);
    cfg.hoverAnim = IniStr("Animations", "HoverAnim", d.hoverAnim);
    cfg.dropAnim  = IniStr("Animations", "DropAnim",  d.dropAnim);

    cfg.disableParachute = IniBool("Powers", "DisableParachute", d.disableParachute);
    cfg.headFix          = IniBool("Animations", "HeadFix", d.headFix);
    cfg.animFlags        = IniInt ("Animations", "AnimFlags", d.animFlags);
    cfg.animLock         = IniBool("Animations", "AnimLock",  d.animLock);
}
