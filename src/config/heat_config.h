#pragma once

#include <array>
#include <string>
#include <unordered_map>
#include "flight/flight_controller.h"

namespace superman::heat {
using flight_detail::Vec3;
enum class Mode { Laser, Slice, Blast, Freeze, Electric };
inline bool sustained(Mode m) { return m == Mode::Laser || m == Mode::Freeze || m == Mode::Electric; }
enum class Phase { Idle, Selecting, Warmup, Firing, Sweeping, Burst, Recovery };
enum class Cue { Start, Laser, Slice, Blast };

struct Eyes {
    Vec3 left{}, right{};
    float spacing = .032f, forward = .095f, up = .055f;
    bool glow = false;
};
struct Color { int r, g, b; };
struct Sound { std::string name, set; };

// Внутри контроллера все интервалы в секундах, включая значения из полей *Ms.
struct Config {
    bool enabled = true, unlimited = true, visuals = true, audio = false, hud = true;
    bool boost = true, superboost = true, group = true, mission = true, debug = false;
    std::array<int,5> shortcuts{'1','2','3','4','5'};
    int fire = 'R', select = 'E', glow = 'G';
    float scale = 1, age = .12f;
    Mode mode = Mode::Laser;
    struct Laser {
        float range = 180, warmup = .07f, fade = .1f, width = .014f, tick = .05f;
        float start = 180, peak = 360, heat = .75f, engine = 240;
        bool ignite = false, explode = false;
        float fireAfter = .45f, explodeAfter = 2.5f;
    } laser;
    struct Slice {
        float range = 95, warmup = .05f, duration = .28f, recovery = .35f;
        bool vertical = false, alternate = true;
        float half = 2.2f, angle = 12, step = .2f;
        int samples = 6;
        bool split = true;
        int maxSplits = 2;
        float splitLife = 2.4f, splitRange = 35.f;
        float width = .015f, damage = 450, engine = 350, impulse = 6;
    } slice;
    struct Blast {
        float range = 220, burst = .20f, recovery = .9f;
        float width = .045f, damageMin = 300, damageMax = 1100, engineMin = 350, engineMax = 1400;
        float radiusMin = 2, radiusMax = 6, areaMin = 100, areaMax = 450, impulseMin = 8, impulseMax = 28;
        int targets = 12;
        bool explode = false;
    } blast;
    struct FX {
        Color core{255,242,212}, shell{255,44,12}, halo{255,8,2};
        int coreAlpha = 255, shellAlpha = 185, haloAlpha = 64;
        float shellWidth = 2.2f, haloWidth = 4.5f, hz = 9, pulse = .035f;
        float eyeRange = 1.2f, eyeLight = 2, hitRange = 3, hitLight = 6;
        std::string asset = "core", sparks = "ent_brk_sparking_wires";
        float interval = .085f, size = .7f;
    } fx;
    struct Energy {
        float capacity = 100, drain = 12, slice = 18, minimum = 20, maximum = 45;
        float delay = .8f, regen = 16;
    } energy;
    Eyes eyes;
    std::unordered_map<Hash, Eyes> overrides;
    std::array<Sound, 4> sounds;
    static Config load(const std::wstring& path, const FlightConfig& flight);
};
} // namespace superman::heat
