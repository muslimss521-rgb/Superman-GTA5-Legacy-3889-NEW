#pragma once

#include <cstdint>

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

    std::uint64_t lastShiftTapMs_ = 0;
    FlightState state_ = FlightState::Grounded;

    void enable();
    void disable();
};

} // namespace superman
