#pragma once

#include "lasers/heat_vision.h"
#include "animation/animation_controller.h"
#include "effects/flight_effects_controller.h"

namespace superman {
class Runtime {
public:
    void initialize(HMODULE module);
    void update();
    void shutdown() noexcept;
private:
    bool initialized_ = false;
    HeatVisionController heat_;
    FlightController flight_;
    AnimationController animation_;
    FlightEffectsController effects_;
};
} // namespace superman
