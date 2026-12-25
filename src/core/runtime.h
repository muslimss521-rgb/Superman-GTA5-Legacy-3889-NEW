#pragma once

#include "animation/animation_controller.h"
#include "flight/flight_controller.h"

namespace superman {
class Runtime {
public:
    void initialize();
    void update();
    void shutdown();

private:
    bool initialized_ = false;
    FlightController flightController_;
    AnimationController animationController_;
};
}
