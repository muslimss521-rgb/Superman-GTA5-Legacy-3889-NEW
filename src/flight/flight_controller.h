#pragma once

#include <cstdint>

#include "types.h"

namespace superman {

enum class FlightState {
    Grounded,
    Hover,
    Boost,
    Superboost,
    Landing
};

class FlightController {
public:
    void update(float deltaSeconds);
    void shutdown() noexcept;

    bool isActive() const noexcept { return active_; }
    FlightState state() const noexcept { return state_; }

private:
    bool active_ = false;
    bool previousToggleKeyDown_ = false;
    bool previousShiftDown_ = false;
    bool superboostUntilShiftRelease_ = false;
    bool superboostWasAirborne_ = false;
    bool wasParachuteFreeFall_ = false;
    bool wasFreeFalling_ = false;
    int pendingSuperboostShapeTests_[3] = {0, 0, 0};
    bool pendingSuperboostCollisionFound_ = false;
    float pendingSuperboostSafeDistance_ = 0.0f;
    float currentSpeed_ = 0.0f;
    Vector3 pendingSuperboostStart_{};
    Vector3 pendingSuperboostTarget_{};

    std::uint64_t lastShiftTapMs_ = 0;
    FlightState state_ = FlightState::Grounded;

    void enable();
    void disable();
};

} // namespace superman
