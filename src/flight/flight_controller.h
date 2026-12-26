#pragma once

#include "types.h"

namespace superman {

// Keep these states as the interface used by the animation controller.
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
    FlightState state_ = FlightState::Grounded;
};

} // namespace superman
