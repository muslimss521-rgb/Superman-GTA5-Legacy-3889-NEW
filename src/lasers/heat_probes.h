#pragma once
#include "lasers/heat_math.h"

namespace superman::heat {
struct Face {
    Vec3 left{}, right{}, forward{};
    Vec3 center() const { return (left + right) * .5f; }
};
struct Skeleton {
    int head = -1, left = -1, right = -1;
    Eyes profile{};
    void bind(Ped owner, Hash model, const Config& cfg);
    bool read(Ped owner, Face& out) const;
};
bool cameraPose(Camera& camera);
Target identify(Entity id);
struct Ray {
    int handle = 0;
    Vec3 start{}, end{}, point{}, normal{};
    Target target{};
    bool hit = false;
    Hash material = 0;
};
enum class Stage { Camera, Pair, Wave };
struct Request {
    Stage stage = Stage::Camera;
    std::uint64_t serial = 0, attack = 0;
    double sent = 0, source = 0;
    std::uint64_t waveId = 0;
    Ped owner = 0;
    Hash model = 0;
    Mode mode = Mode::Laser;
    Vec3 origin{}, direction{};
    float speed = 0;
    Ray a{}, b{};
    Target intended{};
    bool failed = false, discarded = false;
    bool pending() const { return a.handle || b.handle; }
    const Ray* primary() const;
};

class Probes {
public:
    bool send(Request r);
    void poll(double now, float maxAge);
    bool pop(Stage stage, Request& result);
    void cancel();
    size_t active() const;
private:
    // Два луча одного направления храним в паре до готовности обоих.
    std::array<Request, 48> slots_{};
    std::uint64_t serial_ = 0;
};
} // namespace superman::heat
