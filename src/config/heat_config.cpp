#include "config/heat_config.h"
#include "config/ini.h"

#include <cwchar>
#include <vector>

namespace superman::heat {
namespace {
using ini::Section;

Color rgb(const std::string& value, Color fallback) {
    Color out{};
    auto p = value.data();
    const auto end = p + value.size();
    for (auto v : {&out.r, &out.g, &out.b}) {
        if (v != &out.r && (p == end || *p++ != ',')) return fallback;
        while (p != end && *p == ' ') ++p;
        const auto result = std::from_chars(p, end, *v);
        if (result.ec != std::errc{} || *v < 0 || *v > 255) return fallback;
        p = result.ptr;
        while (p != end && *p == ' ') ++p;
    }
    return p == end ? out : fallback;
}

Eyes readEyes(const Section& s, Eyes e) {
    e.left.x = s.number(L"LeftOffsetX", e.left.x, -.15f, .15f);
    e.left.y = s.number(L"LeftOffsetY", e.left.y, -.15f, .15f);
    e.left.z = s.number(L"LeftOffsetZ", e.left.z, -.15f, .15f);
    e.right.x = s.number(L"RightOffsetX", e.right.x, -.15f, .15f);
    e.right.y = s.number(L"RightOffsetY", e.right.y, -.15f, .15f);
    e.right.z = s.number(L"RightOffsetZ", e.right.z, -.15f, .15f);
    e.spacing = s.number(L"FallbackHalfSpacingM", e.spacing, .01f, .1f);
    e.forward = s.number(L"FallbackForwardM", e.forward, .01f, .25f);
    e.up = s.number(L"FallbackUpM", e.up, -.15f, .25f);
    e.glow = s.flag(L"GlowOnStart", e.glow);
    return e;
}

void profiles(const std::wstring& path, Config& c) {
    c.eyes = readEyes(Section(path, L"HeatVision.Eyes"), {});
    std::vector<wchar_t> names(32768);
    const auto size = GetPrivateProfileSectionNamesW(names.data(), static_cast<DWORD>(names.size()), path.c_str());
    if (size >= names.size() - 2) return;
    for (auto p = names.data(); p < names.data() + size && *p; p += std::wcslen(p) + 1) {
        std::wstring name(p);
        for (auto& ch : name) if (ch >= L'a' && ch <= L'z') ch = static_cast<wchar_t>(ch - 32);
        const std::wstring prefix = L"HEATVISION.EYES.0X";
        if (name.size() != prefix.size() + 8 || name.compare(0, prefix.size(), prefix)) continue;
        const auto hash = name.substr(prefix.size());
        if (hash.find_first_not_of(L"0123456789ABCDEF") != std::wstring::npos) continue;
        c.overrides[static_cast<Hash>(std::wcstoul(hash.c_str(), nullptr, 16))] =
            readEyes(Section(path, p), c.eyes);
    }
}

int family(int vk) {
    if (vk == VK_LSHIFT || vk == VK_RSHIFT) return VK_SHIFT;
    if (vk == 162 || vk == 163) return VK_CONTROL;
    if (vk == 164 || vk == 165) return VK_MENU;
    return vk;
}
void bindings(Config& c, const FlightConfig& f) {
    bool used[256]{};
    used[VK_F1 + 9] = true;
    if (f.enabled) {
        for (int vk : {f.forwardKey, f.backwardKey, f.leftKey, f.rightKey, f.boostKey, f.toggleKey, int(VK_CONTROL)})
            used[family(vk)] = true;
    }
    for (auto& digit : c.shortcuts) {
        if (used[digit]) digit = 0;
        else used[digit] = true;
    }
    for (auto key : {&c.fire, &c.select, &c.glow}) {
        if (used[family(*key)]) {
            OutputDebugStringW(key == &c.fire ? L"Superman HeatVision: FireKey conflict, disabled\n" :
                key == &c.select ? L"Superman HeatVision: SelectKey conflict, disabled\n" :
                                   L"Superman HeatVision: GlowKey conflict, disabled\n");
            *key = 0;
        } else used[family(*key)] = true;
    }
}
float ms(const Section& s, const wchar_t* key, float seconds, float limit = 10000) {
    return s.number(key, seconds * 1000, 1, limit) / 1000;
}
int integer(const Section& s, const wchar_t* key, int fallback, int low, int high) {
    const auto v = s.number(key, float(fallback), float(low), float(high));
    return v == std::floor(v) ? static_cast<int>(v) : fallback;
}
} // namespace

Config Config::load(const std::wstring& path, const FlightConfig& flight) {
    Config c;
    if (path.empty()) { bindings(c, flight); return c; }
    Section h(path, L"HeatVision");
    c.enabled = h.flag(L"Enabled", true);
    if (!c.enabled) return c;
    c.unlimited = h.flag(L"Unlimited", true);
    c.scale = h.number(L"Damage", 100, 0, 1000) * .01f;
    c.visuals = h.flag(L"Visuals", true);
    c.audio = h.flag(L"Audio", false);
    c.hud = h.flag(L"ShowHud", true);
    c.unarmed = h.flag(L"UnarmedOnlyOnGround", false);
    c.boost = h.flag(L"AllowBoost", true);
    c.superboost = h.flag(L"AllowSuperboost", true);
    c.group = h.flag(L"ProtectPlayerGroup", true);
    c.mission = h.flag(L"ProtectMissionEntities", true);
    c.debug = h.flag(L"DebugEyes", false);
    c.age = ms(h, L"MaxProbeAgeMs", c.age, 500);
    const auto mode = h.read(L"DefaultMode");
    if (mode == "SLICE") c.mode = Mode::Slice;
    if (mode == "BLAST") c.mode = Mode::Blast;
    c.fire = h.binding(L"FireKey", c.fire);
    c.select = h.binding(L"SelectKey", c.select);
    c.glow = h.binding(L"GlowKey", c.glow);
    bindings(c, flight);
    profiles(path, c);

    Section laser(path, L"HeatVision.Laser");
    auto& l = c.laser;
    l.range = laser.number(L"RangeM", l.range, 1, 1000);
    l.warmup = ms(laser, L"WarmupMs", l.warmup);
    l.fade = ms(laser, L"FadeMs", l.fade);
    l.width = laser.number(L"CoreWidthM", l.width, .001f, .2f);
    l.tick = ms(laser, L"DamageTickMs", l.tick, 1000);
    l.start = laser.number(L"DpsStart", l.start, 0, 10000);
    l.peak = std::max(l.start, laser.number(L"DpsMax", l.peak, 0, 10000));
    l.heat = laser.number(L"TimeToMaxHeatSec", l.heat, .01f, 60);
    l.engine = laser.number(L"EngineDamagePerSec", l.engine, 0, 10000);
    l.ignite = laser.flag(L"IgnitePeds", true);
    l.fireAfter = laser.number(L"IgniteAfterSec", l.fireAfter, .01f, 60);
    l.explode = laser.flag(L"ExplodeVehicles", false);
    l.explodeAfter = laser.number(L"ExplodeAfterSec", l.explodeAfter, .01f, 60);

    Section slice(path, L"HeatVision.Slice");
    auto& s = c.slice;
    s.range = slice.number(L"RangeM", s.range, 1, 1000);
    s.warmup = ms(slice, L"WarmupMs", s.warmup);
    s.duration = slice.number(L"SweepSec", s.duration, .02f, 10);
    s.recovery = ms(slice, L"RecoveryMs", s.recovery);
    s.vertical = slice.read(L"Axis") == "VERTICAL";
    s.alternate = slice.flag(L"AlternateDirection", true);
    s.half = slice.number(L"HalfWidthM", s.half, .01f, 20);
    s.angle = slice.number(L"MaxHalfAngleDeg", s.angle, .1f, 80);
    s.step = slice.number(L"SampleStepM", s.step, .01f, 2);
    s.split = slice.flag(L"SplitEnabled",s.split);
    s.maxSplits = integer(slice,L"MaxSplits",s.maxSplits,1,3);
    s.splitLife = slice.number(L"SplitLifetimeSec",s.splitLife,.5f,6.f);
    s.splitRange = slice.number(L"SplitRangeM",s.splitRange,3.f,60.f);
    s.samples = integer(slice, L"MaxSamplesPerFrame", s.samples, 1, 6);
    s.width = slice.number(L"CoreWidthM", s.width, .001f, .2f);
    s.damage = slice.number(L"PedDamage", s.damage, 0, 10000);
    s.engine = slice.number(L"EngineDamage", s.engine, 0, 10000);
    s.impulse = slice.number(L"Impulse", s.impulse, 0, 100);

    Section blast(path, L"HeatVision.Blast");
    auto& b = c.blast;
    b.range = blast.number(L"RangeM", b.range, 1, 1000);
    b.minimum = ms(blast, L"MinChargeMs", b.minimum);
    b.full = std::max(b.minimum + .001f, ms(blast, L"FullChargeMs", b.full, 30000));
    b.burst = ms(blast, L"BurstMs", b.burst);
    b.recovery = ms(blast, L"RecoveryMs", b.recovery);
    b.width = blast.number(L"CoreWidthM", b.width, .001f, .2f);
    b.damageMin = blast.number(L"DirectDamageMin", b.damageMin, 0, 10000);
    b.damageMax = std::max(b.damageMin, blast.number(L"DirectDamageMax", b.damageMax, 0, 10000));
    b.engineMin = blast.number(L"EngineDamageMin", b.engineMin, 0, 10000);
    b.engineMax = std::max(b.engineMin, blast.number(L"EngineDamageMax", b.engineMax, 0, 10000));
    b.radiusMin = blast.number(L"RadiusMinM", b.radiusMin, .1f, 50);
    b.radiusMax = std::max(b.radiusMin, blast.number(L"RadiusMaxM", b.radiusMax, .1f, 50));
    b.areaMin = blast.number(L"AreaDamageMin", b.areaMin, 0, 10000);
    b.areaMax = std::max(b.areaMin, blast.number(L"AreaDamageMax", b.areaMax, 0, 10000));
    b.impulseMin = blast.number(L"ImpulseMin", b.impulseMin, 0, 100);
    b.impulseMax = std::max(b.impulseMin, blast.number(L"ImpulseMax", b.impulseMax, 0, 100));
    b.targets = integer(blast, L"MaxSecondaryTargets", b.targets, 0, 12);
    b.explode = blast.flag(L"ExplodeVehiclesAtFullCharge", false);

    Section fx(path, L"HeatVision.FX");
    auto& v = c.fx;
    v.core = rgb(fx.read(L"CoreRGB"), v.core);
    v.shell = rgb(fx.read(L"ShellRGB"), v.shell);
    v.halo = rgb(fx.read(L"HaloRGB"), v.halo);
    v.coreAlpha = integer(fx, L"CoreAlpha", v.coreAlpha, 0, 255);
    v.shellAlpha = integer(fx, L"ShellAlpha", v.shellAlpha, 0, 255);
    v.haloAlpha = integer(fx, L"HaloAlpha", v.haloAlpha, 0, 255);
    v.shellWidth = fx.number(L"ShellWidthScale", v.shellWidth, 1, 10);
    v.haloWidth = fx.number(L"HaloWidthScale", v.haloWidth, 1, 20);
    v.hz = fx.number(L"PulseHz", v.hz, 0, 60);
    v.pulse = fx.number(L"PulseAmount", v.pulse, 0, 1);
    v.eyeRange = fx.number(L"EyeLightRangeM", v.eyeRange, 0, 20);
    v.eyeLight = fx.number(L"EyeLightIntensity", v.eyeLight, 0, 100);
    v.hitRange = fx.number(L"HitLightRangeM", v.hitRange, 0, 40);
    v.hitLight = fx.number(L"HitLightIntensity", v.hitLight, 0, 100);
    if (auto a = fx.read(L"SparksAsset", false); !a.empty()) v.asset = a;
    if (auto a = fx.read(L"SparksEffect", false); !a.empty()) v.sparks = a;
    v.interval = ms(fx, L"SparksIntervalMs", v.interval);
    v.size = fx.number(L"SparksScale", v.size, .01f, 5);

    Section energy(path, L"HeatVision.Energy");
    auto& e = c.energy;
    e.capacity = energy.number(L"Capacity", e.capacity, 1, 10000);
    e.drain = energy.number(L"LaserPerSec", e.drain, 0, 10000);
    e.slice = energy.number(L"SliceCost", e.slice, 0, 10000);
    e.minimum = energy.number(L"BlastMinCost", e.minimum, 0, 10000);
    e.maximum = std::max(e.minimum, energy.number(L"BlastMaxCost", e.maximum, 0, 10000));
    e.delay = energy.number(L"RegenDelaySec", e.delay, 0, 60);
    e.regen = energy.number(L"RegenPerSec", e.regen, 0, 10000);

    Section audio(path, L"HeatVision.Audio");
    size_t i = 0;
    for (std::wstring cue : {L"Start", L"Laser", L"Slice", L"Charge", L"Blast"}) {
        c.sounds[i++] = {audio.read((cue + L"Name").c_str(), false), audio.read((cue + L"Set").c_str(), false)};
    }
    c.variable = audio.read(L"ChargeVariable", false);
    return c;
}
} // namespace superman::heat
