#pragma once

#include <cstdint>
#include "types.h"
#include "config/flight_config.h"

namespace superman {

enum class FlightState {
    Grounded,
    Takeoff,
    Hover,
    Boost,
    Superboost,
    Braking,
    Landing
};

class FlightController {
public:
    void initialize(const FlightConfig& config);
    void update(float deltaSeconds);
    void shutdown() noexcept;
    bool consumeSonicBoom() noexcept;
    bool consumeLandingImpact() noexcept;
    float speed() const noexcept { return speed_; }
    bool isActive() const noexcept { return active_; }
    FlightState state() const noexcept { return state_; }

private:
    struct Vec3 { float x=0, y=0, z=0; };
    struct Sweep {
        int handle=0;
        bool complete=false;
        bool hit=false;
        bool failed=false;
        Vector3 position{};
        Vector3 normal{};
    };

    FlightConfig config_{};
    FlightState state_=FlightState::Grounded;
    bool configured_=false, active_=false;
    bool previousToggle_=false, previousShift_=false, superboostLatched_=false, shiftTapPrimed_=false;
    bool superboostReleaseBraking_=false;
    bool sonicBoomPending_=false, landingPending_=false;
    bool takeoffStarted_=false;
    bool fallTaskCleared_=false;
    bool sweepInFlight_=false;
    float hoverBobTime_=0.0f;
    std::uint64_t lastShiftTapMs_=0;
    float stateTimer_=0.0f, speed_=0.0f, yawPrevious_=0.0f, yawRate_=0.0f;
    float bodyPitch_=0.0f, bodyRoll_=0.0f;
    float bodyYaw_=0.0f;
    float brakingDragRate_=2.8f;
    Vec3 velocity_{}, pendingStart_{}, pendingTarget_{};
    Sweep sweeps_[3]{};

    void enable(Ped ped);
    void disable(Ped ped) noexcept;
    void clearSweeps() noexcept;
    bool updateSuperboostSweep(Ped ped, const Vec3& displacement, float dt);
};

} // namespace superman
