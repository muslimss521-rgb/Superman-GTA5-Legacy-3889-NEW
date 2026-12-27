#pragma once

#include <array>
#include "flight/flight_controller.h"

namespace superman {
class FlightEffectsController {
public:
    void initialize(const FlightConfig& config, HMODULE module = nullptr);
    void update(const FlightFrame& frame);
    void shutdown() noexcept;
private:
    enum class Shake { Off, Lift, Dive, Impact };
    struct Burst {
        const char* name = nullptr;
        Vector3 position{};
        float scale = 0.0f, ttl = 0.0f;
    };
    HMODULE module_ = nullptr;
    FlightConfig config_{};
    std::array<Burst, 3> bursts_{};
    std::array<Entity, 4096> entities_{};
    bool requested_ = false, ownsShake_ = false;
    int wind_ = -1;
    Any trail_ = 0;
    float windDelay_ = 0.0f, trailDelay_ = 0.0f;
    bool tracking_ = false;
    float depth_ = 0.f, lateral_ = 0.f, vertical_ = 0.f;
    Cam camera_ = 0;
    float fovOffset_ = 0.0f, impactTime_ = 0.0f;
    Shake shake_ = Shake::Off;
    void updateFov(const FlightFrame& frame, float ratio);
    void releaseCamera() noexcept;
    void setShake(Shake kind, float intensity);
    void updateWind(bool fast, float dt);
    void updateParticles(const FlightFrame& frame, float ratio);
    void shockwave(Ped player, const Vector3& center);
};
} // namespace superman
