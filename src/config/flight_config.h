#pragma once

#include <windows.h>

namespace superman {

// Снимок настроек на одну сессию скрипта. В тике нет чтения INI и разбора строк.
struct FlightConfig {
    bool enabled = true, debugFlight = false;
    DWORD flightTapMs = 400;
    int toggleKey = VK_SPACE, forwardKey = 'W', backwardKey = 'S';
    int leftKey = 'A', rightKey = 'D', boostKey = VK_SHIFT;
    bool safeToggleLanding = true;
    bool superboostDoubleTap = true;
    DWORD doubleTapWindowMs = 800;
    float superboostFreezeSeconds = 1.0f;

    // Скорости в м/с, коэффициенты экспоненты в 1/с, расстояния в метрах.
    float hoverSpeed = 10.0f, boostSpeed = 100.0f, superboostSpeed = 333.3333f;
    float accelerationRate = 3.5f, brakingRate = 2.2f, turnRate = 2.8f;
    float hoverDragRate = 2.8f, boostDragRate = 1.5f;
    float takeoffDuration = 0.28f, takeoffImpulse = 11.0f;
    float collisionClearance = 1.85f, superboostCollisionRadius = 0.65f;

    bool cameraShakeEnabled = true, landingShockwaveEnabled = true, sonicBoomEnabled = true;
    bool windEnabled = true, airTrailEnabled = true, dynamicFovEnabled = true;
    float fovGain = 12.0f;

    static FlightConfig load(HMODULE module);
};

} // namespace superman
