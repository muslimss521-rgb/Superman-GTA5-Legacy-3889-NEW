#pragma once
namespace superman {
enum class FlightState { Grounded, Takeoff, Hover, Boost, Superboost, Braking, Landing };
class FlightController {
public:
    void update(float deltaSeconds);
    FlightState state() const noexcept { return state_; }
private:
    FlightState state_ = FlightState::Grounded;
};
}
