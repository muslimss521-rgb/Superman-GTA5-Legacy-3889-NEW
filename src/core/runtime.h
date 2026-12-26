#pragma once
#include "animation/animation_controller.h"
#include "flight/flight_controller.h"
#include "effects/flight_effects_controller.h"
#include "config/flight_config.h"

namespace superman {
class Runtime {
public:
    void initialize();
    void update();
    void shutdown();
private:
    bool initialized_ = false;
    FlightConfig flightConfig_{};
    FlightController flightController_;
    AnimationController animationController_;
    FlightEffectsController flightEffects_;
};
}
