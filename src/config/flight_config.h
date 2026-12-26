#pragma once
#include <string>

namespace superman {

struct FlightConfig {
    bool enabled = true;
    int toggleKey = 'H';
    int forwardKey = 'W';
    int backwardKey = 'S';
    int leftKey = 'A';
    int rightKey = 'D';
    int boostKey = 0x10; // VK_SHIFT

    float hoverSpeed = 10.0f;
    float boostSpeed = 100.0f;
    float superboostSpeed = 333.3333f;
    float accelerationRate = 3.5f;
    float brakingRate = 2.2f;
    float turnRate = 2.8f;
    float takeoffDuration = 0.28f;
    float takeoffImpulse = 11.0f;
    float superboostDoubleTapWindow = 0.80f;
    float collisionClearance = 1.85f;
    float superboostCollisionRadius = 0.65f;
    bool superboostExitOnRelease = false;
    bool superboostDoubleTap = true;
    float superboostFreezeSeconds = 1.0f;
    bool cameraShakeEnabled = true;
    bool landingShockwaveEnabled = true;
    bool sonicBoomEnabled = true;

    static FlightConfig load(const std::string& iniPath);
};

} // namespace superman
