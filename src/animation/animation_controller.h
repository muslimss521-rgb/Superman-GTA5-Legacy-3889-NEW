#pragma once

#include "flight/flight_controller.h"

namespace superman {
class AnimationController {
public:
    void initialize(const FlightConfig& config) noexcept;
    void update(const FlightFrame& frame);
    void shutdown() noexcept;
private:
    Ped owner_ = 0;
    Hash model_ = 0;
    int current_ = -1;
    float freezeSeconds_ = 1.0f;
    float requestDelay_ = 0.0f;
    bool conflict_ = false, swimming_ = false;
    float conflictRetry_ = 0;
    int lastChute_ = -1;
    BOOL flag362_ = FALSE, flag363_ = FALSE, hadChute_ = FALSE;
    int bag_ = 0, texture_ = 0, palette_ = 0, ammo_ = 0;

    void acquire(Ped ped);
    void suppressFall(float dt, bool entering);
    void play(int index);
};
} // namespace superman
