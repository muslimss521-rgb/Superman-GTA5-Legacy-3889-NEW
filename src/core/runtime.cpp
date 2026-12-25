#include "core/runtime.h"

#include "config/config.h"
#include "natives.h"

namespace superman {
void Runtime::initialize() {
    if (initialized_) return;
    Config::load("Superman.ini");
    initialized_ = true;
}

void Runtime::update() {
    if (!initialized_) return;
    flightController_.update(MISC::GET_FRAME_TIME());
}

void Runtime::shutdown() {
    if (!initialized_) return;
    flightController_.shutdown();
    initialized_ = false;
}
}
