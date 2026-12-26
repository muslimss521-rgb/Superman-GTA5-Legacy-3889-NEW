#pragma once

#include <cstdint>

#include "types.h"
#include "flight/flight_controller.h"

namespace superman {
class AnimationController {
public:
    // Verifies the active flight animation every game tick.
    // Replays it only if GTA has interrupted or replaced the requested loop.
    void update(Ped player, FlightState state, bool flying);
    void shutdown() noexcept;

private:
    const char* currentDictionary_ = nullptr;
    const char* currentClip_ = nullptr;
    FlightState currentState_ = FlightState::Grounded;
    std::uint64_t lastCheckMs_ = 0;
    bool hasCurrentAnimation_ = false;
    bool superboostFallbackActive_ = false;
    std::uint64_t animationAttemptStartedMs_ = 0;
};
}
