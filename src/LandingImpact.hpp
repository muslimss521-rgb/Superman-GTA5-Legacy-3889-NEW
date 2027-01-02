#pragma once

// C++17, ScriptHookV. Own one instance on the game script thread.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#ifdef BW_EMBEDDED_LANDING_IMPACT
namespace BW::Impact {
#else
#include <Windows.h>
#include "main.h"
#include "natives.h"
#endif

struct LandingImpactConfig {
    bool  Enabled = true;
    float MinImpactSpeed = 15.0f;           // downward m/s, exclusive
    float MinCrackSize = 3.0f;              // diameter in metres
    float MaxCrackSize = 8.0f;
    int   DecalType = 1030;                 // paint in the stock table, see the radial cuts below
    float DecalDuration = 60.0f;            // seconds
    float ShockwaveRadiusMultiplier = 1.0f;
    float BaseShockwaveForce = 10.0f;
    float MaxShockwaveForce = 38.0f;
    float CameraShakeIntensity = 0.35f;
    bool  SoundEnabled = true;

    static LandingImpactConfig Load(const char* absolutePath) {
        LandingImpactConfig c;
        if (!absolutePath || !*absolutePath) return c;
        constexpr const char* section = "LandingImpact";
        auto read = [&](const char* key, char (&buf)[64]) {
            DWORD n = GetPrivateProfileStringA(section, key, "", buf, sizeof buf, absolutePath);
            if (!n || n >= sizeof buf - 1) return false;
            buf[std::strcspn(buf, ";#")] = 0;
            auto len = std::strlen(buf);
            while (len && (buf[len-1] == ' ' || buf[len-1] == '\t')) buf[--len] = 0;
            return len != 0;
        };
        auto number = [&](const char* key, float fallback, float low, float high) {
            char buf[64]{};
            if (!read(key, buf)) return fallback;
            char* end = nullptr;
            const double n = std::strtod(buf, &end);
            if (end == buf || *end || !std::isfinite(n) || n < low || n > high) return fallback;
            return static_cast<float>(n);
        };
        auto integer = [&](const char* key, int fallback, int low, int high) {
            char buf[64]{};
            if (!read(key, buf)) return fallback;
            if (high == 1) {
                if (_stricmp(buf, "true") == 0) return 1;
                if (_stricmp(buf, "false") == 0) return 0;
            }
            char* end = nullptr;
            const long n = std::strtol(buf, &end, 10);
            if (end == buf || *end || n < low || n > high) return fallback;
            const int v = static_cast<int>(GetPrivateProfileIntA(section, key, fallback, absolutePath));
            return v == n ? v : fallback;
        };
        c.Enabled = integer("Enabled", 1, 0, 1) != 0;
        c.SoundEnabled = integer("SoundEnabled", 1, 0, 1) != 0;
        c.DecalType = integer("DecalType", c.DecalType, 1, 65535);
        c.MinImpactSpeed = number("MinImpactSpeed", c.MinImpactSpeed, 0.0f, 5000.0f);
        c.MinCrackSize = number("MinCrackSize", c.MinCrackSize, 0.1f, 30.0f);
        c.MaxCrackSize = number("MaxCrackSize", c.MaxCrackSize, 0.1f, 30.0f);
        c.DecalDuration = number("DecalDuration", c.DecalDuration, 0.1f, 600.0f);
        c.ShockwaveRadiusMultiplier = number("ShockwaveRadiusMultiplier", c.ShockwaveRadiusMultiplier, 0, 4);
        c.BaseShockwaveForce = number("BaseShockwaveForce", c.BaseShockwaveForce, 0, 150);
        c.MaxShockwaveForce = number("MaxShockwaveForce", c.MaxShockwaveForce, 0, 150);
        c.CameraShakeIntensity = number("CameraShakeIntensity", c.CameraShakeIntensity, 0, 2);
        if (c.MaxCrackSize < c.MinCrackSize) c.MaxCrackSize = c.MinCrackSize;
        if (c.MaxShockwaveForce < c.BaseShockwaveForce) c.MaxShockwaveForce = c.BaseShockwaveForce;
        return c;
    }
};

class LandingImpact final {
public:
    struct Hit {
        float x, y, z, speed, size, radius, force;
    };

    explicit LandingImpact(const char* iniPath = ".\\Superman.ini") {
        if (iniPath && *iniPath) {
            const DWORD n = GetFullPathNameA(iniPath, sizeof m_path, m_path, nullptr);
            if (!n || n >= sizeof m_path) m_path[0] = 0;
        }
        m_cfg = LandingImpactConfig::Load(m_path);
    }
    LandingImpact(const LandingImpact&) = delete;
    LandingImpact& operator=(const LandingImpact&) = delete;
    ~LandingImpact() { Shutdown(); }

    const LandingImpactConfig& Config() const noexcept { return m_cfg; }
    const Hit& LastHit() const noexcept { return m_lastHit; }
    float PeakSpeed() const noexcept { return m_maxFallSpeed; }

    void Reload() {
        const auto next = LandingImpactConfig::Load(m_path);
        if (!next.Enabled) Shutdown();
        else CancelFall();
        m_cfg = next;
    }

    void CancelFall() noexcept {
        m_ped = 0;
        m_wasInAir = false;
        m_maxFallSpeed = 0.0f;
    }

    // True exactly once for a confirmed hard landing. Call even on the ground.
    bool Update(Ped ped, bool isFlying) {
        TickEffects();
        if (!m_cfg.Enabled || !ValidPed(ped)) {
            CancelFall();
            return false;
        }
        if (m_ped != ped) {
            CancelFall();
            m_ped = ped;
        }

        const bool inAir = ENTITY::IS_ENTITY_IN_AIR(ped) || isFlying;
        if (inAir) {
            m_wasInAir = true;
            const auto vel = ENTITY::GET_ENTITY_VELOCITY(ped);
            if (std::isfinite(vel.z) && -vel.z > m_maxFallSpeed) m_maxFallSpeed = -vel.z;
            if (m_maxFallSpeed > m_cfg.MinImpactSpeed) RequestCore();
            return false;
        }
        if (!m_wasInAir) return false;
        return TriggerGroundCrack(ped, m_maxFallSpeed);
    }

    // Optional entry for a controller with its own confirmed ground probe.
    // Consume the peak before effects. The next grounded tick cannot repeat it.
    bool TriggerGroundCrack(Ped ped, float incomingSpeed, const float* supportZ = nullptr) {
        float speed = incomingSpeed;
        if (ped == m_ped && m_maxFallSpeed > speed) speed = m_maxFallSpeed;
        CancelFall();
        if (!m_cfg.Enabled || !std::isfinite(speed) || speed <= m_cfg.MinImpactSpeed ||
            !ValidPed(ped) || PED::IS_PED_ON_VEHICLE(ped)) return false;

        const auto pos = ENTITY::GET_ENTITY_COORDS(ped, true);
        if (!Finite(pos.x, pos.y, pos.z)) return false;
        float groundZ = 0.0f;
        const bool found = MISC::GET_GROUND_Z_FOR_3D_COORD(
            pos.x, pos.y, pos.z + 1.0f, &groundZ, false, false) != 0;
        if (supportZ && std::isfinite(*supportZ)) {
            // Do not stamp a road underneath the actual roof or bridge.
            if (!found || !std::isfinite(groundZ) || std::fabs(groundZ - *supportZ) > 0.15f)
                groundZ = *supportZ;
        } else if (!found) return false;
        if (!std::isfinite(groundZ) || pos.z - groundZ > 2.0f || groundZ > pos.z + 0.3f)
            return false;

        const float t = std::clamp((speed - m_cfg.MinImpactSpeed) / 75.0f, 0.0f, 1.0f);
        const float size = Lerp(m_cfg.MinCrackSize, m_cfg.MaxCrackSize, t);
        m_lastHit = {pos.x, pos.y, groundZ, speed, size,
                     (6.0f + 14.0f * t) * m_cfg.ShockwaveRadiusMultiplier,
                     Lerp(m_cfg.BaseShockwaveForce, m_cfg.MaxShockwaveForce, t)};

        Mark& m = m_marks[m_next++ % MarkCount];
        m_hasMarks = true;
        Clear(m);
        m.born = Now();
        m.life = static_cast<Millis>(m_cfg.DecalDuration * 1000.0f + 0.5f);
        m.center = {pos.x, pos.y, groundZ};
        m.scale = 0.75f + 1.65f * t;
        m.decal = GRAPHICS::ADD_DECAL(m_cfg.DecalType, pos.x, pos.y, groundZ + 0.02f,
            0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, size, size,
            0.14f, 0.125f, 0.11f, 0.65f, m_cfg.DecalDuration, false, false, false);
#ifndef BW_EMBEDDED_LANDING_IMPACT
        BuildCuts(m, size);
#endif
        RequestCore();
        EmitDebris(m, 0);
        if (m_cfg.CameraShakeIntensity > 0.0f)
            CAM::SHAKE_GAMEPLAY_CAM("SMALL_EXPLOSION_SHAKE",
                                    m_cfg.CameraShakeIntensity * (0.35f + 0.65f * t));
        if (m_cfg.SoundEnabled)
            AUDIO::PLAY_SOUND_FROM_COORD(-1, "LANDING_GEAR_HARD", pos.x, pos.y, groundZ,
                                         nullptr, false, 0, false);
        ApplyShockwave(ped, m_lastHit);
        return true;
    }

    // For manual contact mode use this instead of Update on non-sampling frames.
    void TickEffects() {
        if (!m_cfg.Enabled || !m_hasMarks) return;
        const Millis now = Now();
        m_hasMarks = false;
        for (auto& m : m_marks) {
            if (!m.life) continue;
            const Millis age = now - m.born; // unsigned subtraction survives timer wrap
            if (age >= m.life) { Clear(m); continue; }
            m_hasMarks = true;
            if (m.scale > 0.0f) EmitDebris(m, age);
#ifndef BW_EMBEDDED_LANDING_IMPACT
            DrawCuts(m, age);
#endif
        }
    }

    // Call on the game script thread, before unregistering the script.
    void Shutdown() {
        CancelFall();
        for (auto& m : m_marks) Clear(m);
        m_hasMarks = false;
        if (m_coreRequested) STREAMING::REMOVE_NAMED_PTFX_ASSET("core");
        m_coreRequested = false;
    }

private:
    using Millis = std::uint32_t;
    struct Point { float x, y, z; };
#ifndef BW_EMBEDDED_LANDING_IMPACT
    struct Cut { Point a, b; float width; unsigned delay; };
#endif
    struct Mark {
        int decal;
        Millis born, life;
        Point center;
        float scale;
#ifndef BW_EMBEDDED_LANDING_IMPACT
        Cut cuts[30];
        int count;
        float radius;
#endif
    };
    static constexpr unsigned MarkCount = 8;
    static constexpr int PoolSize = 1024;

    static Millis Now() { return static_cast<Millis>(MISC::GET_GAME_TIMER()); }
    static bool Finite(float x, float y, float z) {
        return std::isfinite(x) && std::isfinite(y) && std::isfinite(z);
    }
    static float Lerp(float a, float b, float t) { return a + (b - a) * t; }
    static bool ValidPed(Ped p) {
        return p && ENTITY::DOES_ENTITY_EXIST(p) && !ENTITY::IS_ENTITY_DEAD(p, false) &&
               !PED::IS_PED_IN_ANY_VEHICLE(p, false) && !ENTITY::IS_ENTITY_IN_WATER(p);
    }
    static void Clear(Mark& m) {
        if (m.decal > 0 && GRAPHICS::IS_DECAL_ALIVE(m.decal)) GRAPHICS::REMOVE_DECAL(m.decal);
        m = {};
    }

    void RequestCore() {
        if (m_coreRequested) return;
        STREAMING::REQUEST_NAMED_PTFX_ASSET("core");
        m_coreRequested = true;
    }
    static void EmitDebris(Mark& m, Millis age) {
        if (age > 750) { m.scale = 0; return; }
        if (!STREAMING::HAS_NAMED_PTFX_ASSET_LOADED("core")) return;
        GRAPHICS::USE_PARTICLE_FX_ASSET("core");
        GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD("ent_dst_concrete_large",
            m.center.x, m.center.y, m.center.z, 0.0f, 0.0f, 0.0f, m.scale, false, false, false);
        m.scale = 0;
    }

    static void ApplyShockwave(Ped hero, const Hit& hit) {
        if (hit.radius <= 0.0f || hit.force <= 0.0f) return;
        int handles[PoolSize];
        auto push = [&](Entity e, bool car) {
            if (!e || e == hero || !ENTITY::DOES_ENTITY_EXIST(e)) return;
            if (car) {
                if (!ENTITY::IS_ENTITY_A_VEHICLE(e)) return;
            } else if (!ENTITY::IS_ENTITY_A_PED(e) || PED::IS_PED_A_PLAYER(e) ||
                       ENTITY::IS_ENTITY_DEAD(e, false) || PED::IS_PED_IN_ANY_VEHICLE(e, false)) return;

            const auto p = ENTITY::GET_ENTITY_COORDS(e, true);
            const float dx = p.x - hit.x, dy = p.y - hit.y, dz = p.z - hit.z;
            const float d2 = dx*dx + dy*dy + dz*dz;
            if (!std::isfinite(d2) || d2 >= hit.radius * hit.radius) return;
            const float dist = std::sqrt(d2);
            const float falloff = 1.0f - dist / hit.radius;
            const float magnitude = hit.force * falloff;
            const float inv = dist > 0.0001f ? 1.0f / dist : 0.0f;
            const float nz = (inv > 0.0f ? dz * inv : 1.0f) + (car ? 0.45f : 0.55f);
            if (car) {
                if (ENTITY::IS_ENTITY_STATIC(e) && VEHICLE::IS_VEHICLE_SEAT_FREE(e, -1, false))
                    ENTITY::FREEZE_ENTITY_POSITION(e, false);
            } else {
                PED::SET_PED_TO_RAGDOLL(e, 2500, 2500, 0, false, false, false);
            }
            ENTITY::APPLY_FORCE_TO_ENTITY(e, 1, dx * inv * magnitude, dy * inv * magnitude,
                nz * magnitude, 0.0f, 0.0f, car ? -0.3f : 0.0f, 0, false, true, true, false, true);
        };
        const int cars = std::clamp(worldGetAllVehicles(handles, PoolSize), 0, PoolSize);
        for (int i = 0; i < cars; ++i) push(handles[i], true);
        const int people = std::clamp(worldGetAllPeds(handles, PoolSize), 0, PoolSize);
        for (int i = 0; i < people; ++i) push(handles[i], false);
    }

#ifndef BW_EMBEDDED_LANDING_IMPACT
    // Stock decal 1030 is paint. Draw the actual fractured edges independently.
    // BlackWhite supplies its existing terrain-aware crack renderer instead.
    static void BuildCuts(Mark& m, float size) {
        m.radius = size * 0.5f;
        unsigned seed = m.born ^ 0x6451a7u;
        auto jitter = [&]() {
            seed = 1664525u * seed + 1013904223u;
            return float(seed >> 8) * (2.0f / 16777216.0f) - 1.0f;
        };
        auto extend = [&](Point& a, float angle, float length, float width, unsigned delay) {
            Point b{a.x + std::cos(angle)*length, a.y + std::sin(angle)*length, 0.0f};
            if (!MISC::GET_GROUND_Z_FOR_3D_COORD(b.x, b.y, a.z + 0.8f, &b.z, false, false) ||
                !std::isfinite(b.z) || std::fabs(b.z-a.z) > 0.08f + length*0.55f) return false;
            m.cuts[m.count++] = {a, b, width, delay};
            a = b;
            return true;
        };
        const float rotation = jitter() * 3.14159265f;
        for (int arm = 0; arm < 6; ++arm) {
            const float angle = rotation + arm * 1.04719755f + jitter()*0.16f;
            Point tip = m.center;
            for (int i = 0; i < 4; ++i) {
                const float width = std::clamp(size*0.008f, 0.018f, 0.065f)*(1.0f - i*0.2f);
                if (!extend(tip, angle + jitter()*0.41f, m.radius*(0.24f + jitter()*0.04f),
                            width, 34u*i)) break;
                if (i == 1 && !(arm & 1)) {
                    Point fork = tip;
                    for (int j = 0; j < 2; ++j)
                        if (!extend(fork, angle + 0.96f + jitter()*0.3f, m.radius*0.15f,
                                    width*(0.52f - j*0.16f), 68u + 34u*j)) break;
                }
            }
        }
    }

    static void DrawCuts(const Mark& m, Millis age) {
        const auto cam = CAM::GET_GAMEPLAY_CAM_COORD();
        const float x = cam.x - m.center.x, y = cam.y - m.center.y, z = cam.z - m.center.z;
        if (x*x + y*y + z*z > 45.0f*45.0f ||
            !CAM::IS_SPHERE_VISIBLE(m.center.x, m.center.y, m.center.z, m.radius+0.5f)) return;
        const int alpha = int(235.0f * std::clamp(float(m.life-age)/500.0f, 0.0f, 1.0f));
        auto face = [alpha](Point a, Point b, Point c) {
            GRAPHICS::DRAW_POLY(a.x,a.y,a.z, b.x,b.y,b.z, c.x,c.y,c.z, 19,16,14,alpha);
            GRAPHICS::DRAW_POLY(a.x,a.y,a.z, c.x,c.y,c.z, b.x,b.y,b.z, 19,16,14,alpha);
        };
        for (int i = 0; i < m.count; ++i) {
            const Cut& c = m.cuts[i];
            if (age < c.delay) continue;
            const float dx = c.b.x - c.a.x, dy = c.b.y - c.a.y;
            const float w = c.width / std::sqrt(dx*dx + dy*dy + 1e-10f);
            auto edge = [&](Point p, float side) {
                return Point{p.x - dy*w*side, p.y + dx*w*side, p.z + 0.015f};
            };
            const Point a = edge(c.a, 1), b = edge(c.a, -1);
            const Point d = edge(c.b, 0.55f), e = edge(c.b, -0.55f);
            face(a, b, d);
            face(b, e, d);
        }
    }
#endif

    char m_path[1024]{};
    LandingImpactConfig m_cfg{};
    Hit m_lastHit{};
    Ped m_ped = 0;
    float m_maxFallSpeed = 0;
    bool m_wasInAir = false, m_coreRequested = false, m_hasMarks = false;
    unsigned m_next = 0;
    Mark m_marks[MarkCount]{};
};

#ifdef BW_EMBEDDED_LANDING_IMPACT
} // namespace BW::Impact
#endif
