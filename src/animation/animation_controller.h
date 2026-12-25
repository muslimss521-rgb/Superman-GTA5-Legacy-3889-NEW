#pragma once

#include <cstdint>

#include "types.h"
#include "flight/flight_controller.h"

namespace superman {
class AnimationController {
public:
    // Checks the active flight animation at most once every 100 ms.
    // A changed flight state is handled immediately.
    void update(Ped player, FlightState state, bool flying);
    void shutdown() noexcept;

private:
    const char* currentDictionary_ = nullptr;
    const char* currentClip_ = nullptr;
    FlightState currentState_ = FlightState::Grounded;
    std::uint64_t lastCheckMs_ = 0;
    bool hasCurrentAnimation_ = false;
};
}
