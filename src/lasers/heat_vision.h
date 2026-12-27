#pragma once

#include "lasers/heat_hits.h"
#include "lasers/heat_render.h"

namespace superman::heat {
class HeatVisionController {
public:
    void initialize(Config config, bool sharedCore);
    void update(const FlightFrame& frame);
    void shutdown() noexcept;
    bool aiming() const;
    Phase phase() const { return phase_; }
    Mode mode() const { return mode_; }
    float energy() const { return static_cast<float>(energy_); }
    size_t pending() const { return probes_.active(); }
private:
    struct Input { bool fire = false, menu = false, glow = false; int digits = 0; };
    Config cfg_{};
    Probes probes_;
    Hits hits_;
    Renderer render_;
    Skeleton skeleton_;
    Ped owner_ = 0;
    Hash model_ = 0;
    Camera camera_{}, locked_{};
    Face face_{}, release_{};
    Request aim_{}, pair_{};
    Mode mode_ = Mode::Laser, preview_ = Mode::Laser;
    Phase phase_ = Phase::Idle;
    Input last_{};
    bool previousLeft_ = false, previousRight_ = false;
    double lookAt_ = 0;
    bool enabled_ = false, glow_ = false, facing_ = false, sampled_ = false;
    bool full_ = false, waitRelease_ = false;
    std::uint64_t attack_ = 0;
    double now_ = 0, began_ = 0, fired_ = 0, readyAt_ = 0, fadeUntil_ = 0, labelUntil_ = 0;
    double energy_ = 0, spent_ = 0, pulseUntil_ = 0, waveUntil_ = 0;
    float speed_ = 0, q_ = 0, sign_ = 1, nextSign_ = 1, offset_ = 0;

    bool available(Ped ped, const FlightFrame& frame) const;
    bool rifleRequested_ = false;
    void cancel();
    bool canStart() const;
    float limit() const;
    void spend(double cost);
    void select();
    void begin();
    void releaseBlast();
    void sweep();
    void draw(bool valid);
    Request tag(Stage stage) const;
    void aim(const Camera& cam, float range);
    void trace(const Face& face, Vec3 point, float range);
    bool fresh(const Request& r) const;
    bool same(const Request& r) const;
    void results();
    void advance(bool held, float dt);
};
} // namespace superman::heat

namespace superman {
using heat::HeatVisionController;
}
