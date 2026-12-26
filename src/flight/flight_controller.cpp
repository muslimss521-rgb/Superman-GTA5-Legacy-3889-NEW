#include "flight/flight_controller.h"

namespace superman {

// Flight implementation intentionally cleared.
// The next flight mechanic will be added here from the new specification.
void FlightController::update(float /*deltaSeconds*/) {
    active_ = false;
    state_ = FlightState::Grounded;
}

void FlightController::shutdown() noexcept {
    active_ = false;
    state_ = FlightState::Grounded;
}

} // namespace superman
