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

    flightController_.update(GAMEPLAY::GET_FRAME_TIME());

    const Ped player = PLAYER::PLAYER_PED_ID();
    animationController_.update(
        player,
        flightController_.state(),
        flightController_.isActive()
    );
}

void Runtime::shutdown() {
    if (!initialized_) return;
    animationController_.shutdown();
    flightController_.shutdown();
    initialized_ = false;
}
}
