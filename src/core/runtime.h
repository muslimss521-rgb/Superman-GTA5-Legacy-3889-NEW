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
    // Меняем только запрошенные типы защиты и возвращаем исходные биты педа.
    Ped protectedPed_ = 0;
    Hash protectedModel_ = 0;
    bool suppressBlast_ = true, changedBlast_ = false;
    unsigned protectionMask_ = 0, added_ = 0;
    float grace_ = 2.f, remaining_ = 0.f;
    bool invincible_ = false, granted_ = false, lastGust_ = false;
    float gustDelay_ = 0;
    heat::Config gustConfig_{};
    void powers(float dt);
    void updateProtection(bool active, float dt);
    void releaseProtection() noexcept;
    HMODULE module_ = nullptr;
    bool initialized_ = false, lastPower_ = false;
    void activate();
    void deactivate() noexcept;
    HeatVisionController heat_;
    FlightController flight_;
    AnimationController animation_;
    FlightEffectsController effects_;
};
} // namespace superman
