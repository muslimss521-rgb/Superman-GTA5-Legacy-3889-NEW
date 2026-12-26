#pragma once

#include <cstdint>
#include "types.h"
#include "flight/flight_controller.h"

namespace superman {
class AnimationController {
public:
    void initialize(float superboostFreezeSeconds) noexcept;
    void update(Ped player, FlightState state, bool flying);
    void shutdown() noexcept;

private:
    const char* currentDictionary_ = nullptr;
    const char* currentClip_ = nullptr;
    FlightState currentState_ = FlightState::Grounded;
    bool hasCurrentAnimation_ = false;
    float superboostFreezeSeconds_ = 1.0f;
};
}
