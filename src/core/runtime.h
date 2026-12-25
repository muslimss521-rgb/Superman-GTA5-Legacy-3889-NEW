#pragma once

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
};
}
