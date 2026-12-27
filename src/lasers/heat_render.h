#pragma once
#include "lasers/heat_probes.h"

namespace superman::heat {
struct View {
    Camera camera{};
    Face face{};
    Mode mode = Mode::Laser;
    Phase phase = Phase::Idle;
    bool valid = false, ready = true, showName = false;
    float glow = 0, heat = 0, energy = 1;
    double now = 0;
    const Request* pair = nullptr;
};
class Renderer {
public:
    void initialize(Config& cfg, bool sharedCore);
    void shutdown(Config& cfg);
    void clear();
    void play(Config& cfg, Cue cue, Ped ped);
    void arc(Vec3 start, Vec3 end, double now);
    void impact(Config& cfg, Mode mode, const Ray& hit, double now);
    void draw(Config& cfg, const View& view);
private:
    struct Spot { Vec3 point{}; double until = 0; float duration = .08f, scale = 1; Target car{}; };
    std::array<Spot, 12> trail_{};
    size_t cursor_ = 0;
    double sparkAt_ = 0, smokeAt_ = 0;
    int start_ = -1, sound_ = -1;
    bool core_ = false, custom_ = false;
};
} // namespace superman::heat
