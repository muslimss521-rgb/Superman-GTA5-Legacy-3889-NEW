#include "config/flight_config.h"
#include "config/ini.h"

namespace superman {
FlightConfig FlightConfig::load(HMODULE module) {
    FlightConfig c;
    using ini::Section;
    const auto path = ini::iniPath(module);
    if (path.empty()) return c;
    const Section f(path, L"Flight"), e(path, L"Effects");
    c.debugFlight = ini::Section(path, L"General").flag(L"Debug", false);
    c.enabled = f.flag(L"Enabled", true);
    c.safeToggleLanding = f.flag(L"SafeToggleLanding", true);
    c.toggleKey = f.binding(L"ToggleKey", c.toggleKey);
    // Старый комплект поставлялся с H. Обновление одного ASI также
    // должно включать двойной пробел. F10 зарезервирована за всем модом.
    if (c.toggleKey == 'H' || c.toggleKey == VK_F1 + 9) c.toggleKey = VK_SPACE;
    c.flightTapMs = static_cast<DWORD>(std::lround(
        f.number(L"FlightDoubleTapMs",400.f,150.f,1000.f)));
    c.forwardKey = f.binding(L"ForwardKey", c.forwardKey);
    c.backwardKey = f.binding(L"BackwardKey", c.backwardKey);
    c.leftKey = f.binding(L"LeftKey", c.leftKey);
    c.rightKey = f.binding(L"RightKey", c.rightKey);
    c.boostKey = f.binding(L"BoostKey", c.boostKey);
    c.superboostDoubleTap = f.flag(L"SuperboostDoubleTap", true);
    c.superboostFreezeSeconds = f.number(L"SuperboostFrozenTimeSec", 1.0f, 0.0f, 3600.0f);
    const float legacySeconds = f.number(L"DoubleTapWindow", 0.8f, 0.1f, 2.0f);
    c.doubleTapWindowMs = static_cast<DWORD>(std::lround(
        f.number(L"DoubleTapWindowMs", legacySeconds * 1000.0f, 100.0f, 2000.0f)));
    c.hoverSpeed = f.number(L"HoverSpeed", 15.0f, 0.1f, 100.0f);
    c.boostSpeed = std::max(c.hoverSpeed, f.number(L"BoostSpeed", 100.0f, 0.1f, 300.0f));
    c.superboostSpeed = std::max(c.boostSpeed, f.number(L"SuperboostSpeed", 333.3333f, 0.1f, 600.0f));
    c.accelerationRate = f.number(L"AccelerationRate", 3.5f, 0.1f, 50.0f);
    c.brakingRate = f.number(L"BrakingRate", 2.2f, 0.1f, 50.0f);
    c.turnRate = f.number(L"TurnRate", 2.8f, 0.1f, 20.0f);
    c.hoverDragRate = f.number(L"HoverDrag", 2.8f, 0.1f, 20.0f);
    c.boostDragRate = f.number(L"BoostDrag", 1.5f, 0.1f, 20.0f);
    c.takeoffDuration = f.number(L"TakeoffDuration", 0.28f, 0.05f, 2.0f);
    c.takeoffImpulse = f.number(L"TakeoffImpulse", 11.0f, 0.1f, 50.0f);
    const float legacyRadius = f.number(L"CollisionRadius", 0.65f, 0.2f, 1.5f);
    c.superboostCollisionRadius = f.number(L"SuperboostCollisionRadius", legacyRadius, 0.2f, 1.5f);
    c.collisionClearance = std::max(c.superboostCollisionRadius,
        f.number(L"CollisionClearance", 1.85f, 0.2f, 10.0f));
    c.cameraShakeEnabled = e.flag(L"CameraShakeEnabled", true);
    c.landingShockwaveEnabled = e.flag(L"LandingShockwaveEnabled", true);
    c.sonicBoomEnabled = e.flag(L"SonicBoomEnabled", true);
    c.windEnabled = e.flag(L"WindEnabled", true);
    c.airTrailEnabled = e.flag(L"AirTrailEnabled", true);
    c.dynamicFovEnabled = e.flag(L"DynamicFovEnabled", true);
    c.fovGain = e.number(L"FovGain", 12.0f, 0.0f, 30.0f);
    return c;
}
} // namespace superman
