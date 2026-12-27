#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include "config/heat_config.h"

namespace superman::heat {
constexpr float rad = .01745329251994329577f;
inline Vec3 vec(Vector3 v) { return {v.x, v.y, v.z}; }
inline bool finite(Vec3 v) { return std::isfinite(v.dot(v)); }
inline Vec3 unit(Vec3 v, Vec3 fallback = {}) {
    const float d = v.length();
    return d > .00001f && std::isfinite(d) ? v * (1 / d) : fallback;
}
inline Vec3 cross(Vec3 a, Vec3 b) {
    return {a.y*b.z-a.z*b.y, a.z*b.x-a.x*b.z, a.x*b.y-a.y*b.x};
}
inline float clamp01(float x) { return std::clamp(x, 0.f, 1.f); }
inline float mix(float a, float b, float t) { return a + (b-a)*t; }

struct Camera {
    Vec3 origin{}, forward{}, right{}, up{};
    float yaw = 0;
};
inline Camera basis(Vec3 origin, Vec3 rot) {
    const float yaw = rot.z * rad, pitch = rot.x * rad;
    Vec3 forward = unit({-std::sin(yaw)*std::cos(pitch), std::cos(yaw)*std::cos(pitch), std::sin(pitch)});
    // Ось вправо определена и в зените, где cross(forward, worldUp) вырождается.
    const Vec3 right{std::cos(yaw), std::sin(yaw), 0};
    const Vec3 bank = right*std::cos(rot.y*rad) - cross(right,forward)*std::sin(rot.y*rad);
    return {origin, forward, bank, cross(bank, forward), rot.z};
}
inline float sweepOffset(float elapsed, float half, float sign, const Config::Slice& s) {
    const float u = clamp01(elapsed/s.duration);
    return sign * (2*u*u*(3-2*u)-1) * half;
}
inline float charge(double elapsed, const Config::Blast& b) {
    if (elapsed + 1.e-6 < b.minimum) return -1;
    if (elapsed + 1.e-6 >= b.full) return 1;
    return clamp01(static_cast<float>((elapsed-b.minimum)/(b.full-b.minimum)));
}
inline float falloff(float distance, float radius) {
    const float f = clamp01(1-distance/radius);
    return f*f;
}
// Интеграл линейного разгона DPS и постоянного плато. F(b)-F(a) корректно
// обрабатывает кадр, внутри которого заканчивается нагрев.
inline double integral(double t, const Config::Laser& l) {
    const double r = std::min<double>(t, l.heat);
    return l.start*r + .5*(l.peak-l.start)*r*r/l.heat + l.peak*(t-r);
}

struct Target {
    Entity id = 0;
    int type = 0;
    Hash model = 0;
    bool operator==(const Target& b) const { return id == b.id && type == b.type && model == b.model; }
};
struct Once {
    std::array<Target, 256> seen{};
    size_t count = 0;
    bool insert(Target t) {
        if (!t.id || count == seen.size()) return false;
        for (size_t i = 0; i < count; ++i) if (seen[i] == t) return false;
        seen[count++] = t;
        return true;
    }
};
} // namespace superman::heat
