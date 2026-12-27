#pragma once
#include "lasers/heat_probes.h"

namespace superman::heat {
// Две временные сетки в позе момента попадания. Исходный drawable не меняется.
struct BodyPart {
    struct Section {
        Vec3 a{}, b{};
        float ra = 0, rb = 0, depth = 1;
        bool seam = false;
    };
    std::array<Section,12> sections{};
    int count = 0;
    Vec3 center{}, velocity{}, axis{}, right{};
    float angle = 0, spin = 0, ground = 0;
    void advance(float dt);
    void draw(float heat, int alpha) const;
private:
    Vec3 transform(Vec3 local) const;
};

struct BodyParts {
    BodyPart upper{}, lower{};
    bool capture(Ped ped, const Ray& hit, float impulse);
};
} // namespace superman::heat
