#include "config/flight_config.h"

#include <Windows.h>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cmath>
#include <string>

namespace superman {
namespace {
std::string readString(const std::string& path, const char* section,
                       const char* key, const char* fallback) {
    char value[128]{};
    GetPrivateProfileStringA(section, key, fallback, value,
                             static_cast<DWORD>(sizeof(value)), path.c_str());
    return value;
}
float readFloat(const std::string& path, const char* section,
                const char* key, float fallback) {
    const std::string value = readString(path, section, key, "");
    if (value.empty()) return fallback;
    char* end = nullptr;
    const float parsed = std::strtof(value.c_str(), &end);
    return (end == value.c_str() || !std::isfinite(parsed)) ? fallback : parsed;
}
bool readBool(const std::string& path, const char* section,
              const char* key, bool fallback) {
    const std::string v = readString(path, section, key, fallback ? "true" : "false");
    if (_stricmp(v.c_str(), "true") == 0 || v == "1" || _stricmp(v.c_str(), "yes") == 0) return true;
    if (_stricmp(v.c_str(), "false") == 0 || v == "0" || _stricmp(v.c_str(), "no") == 0) return false;
    return fallback;
}
int parseKey(std::string value, int fallback) {
    for (char& c : value) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    if (value.size() == 1) return static_cast<unsigned char>(value[0]);
    if (value == "SHIFT" || value == "LSHIFT") return VK_SHIFT;
    if (value == "SPACE") return VK_SPACE;
    if (value == "CTRL") return VK_CONTROL;
    if (value == "ALT") return VK_MENU;
    return fallback;
}
} // namespace

FlightConfig FlightConfig::load(const std::string& iniPath) {
    FlightConfig c;
    c.enabled = readBool(iniPath, "Flight", "Enabled", true);
    c.toggleKey = parseKey(readString(iniPath, "Flight", "ToggleKey", "H"), 'H');
    c.forwardKey = parseKey(readString(iniPath, "Flight", "ForwardKey", "W"), 'W');
    c.backwardKey = parseKey(readString(iniPath, "Flight", "BackwardKey", "S"), 'S');
    c.leftKey = parseKey(readString(iniPath, "Flight", "LeftKey", "A"), 'A');
    c.rightKey = parseKey(readString(iniPath, "Flight", "RightKey", "D"), 'D');
    c.boostKey = parseKey(readString(iniPath, "Flight", "BoostKey", "SHIFT"), VK_SHIFT);
    c.hoverSpeed = readFloat(iniPath, "Flight", "HoverSpeed", 10.0f);
    c.boostSpeed = readFloat(iniPath, "Flight", "BoostSpeed", 100.0f);
    c.superboostSpeed = readFloat(iniPath, "Flight", "SuperboostSpeed", 333.3333f);
    c.accelerationRate = readFloat(iniPath, "Flight", "AccelerationRate", 3.5f);
    c.brakingRate = readFloat(iniPath, "Flight", "BrakingRate", 2.2f);
    c.hoverDragRate = readFloat(iniPath, "Flight", "HoverDrag", 2.8f);
    c.boostDragRate = readFloat(iniPath, "Flight", "BoostDrag", 1.5f);
    c.turnRate = readFloat(iniPath, "Flight", "TurnRate", 2.8f);
    c.takeoffDuration = readFloat(iniPath, "Flight", "TakeoffDuration", 0.28f);
    c.takeoffImpulse = readFloat(iniPath, "Flight", "TakeoffImpulse", 11.0f);

    // Новое имя параметра задаёт окно в миллисекундах; старый ключ в секундах
    // оставлен для обратной совместимости с прежними Superman.ini.
    const float windowMs = readFloat(iniPath, "Flight", "DoubleTapWindowMs", -1.0f);
    c.superboostDoubleTapWindow = windowMs >= 0.0f
        ? windowMs / 1000.0f
        : readFloat(iniPath, "Flight", "DoubleTapWindow", 0.80f);

    c.collisionClearance = readFloat(iniPath, "Flight", "CollisionClearance", 1.85f);
    c.superboostCollisionRadius = readFloat(iniPath, "Flight", "SuperboostCollisionRadius",
        readFloat(iniPath, "Flight", "CollisionRadius", 0.65f));
    c.superboostExitOnRelease = readBool(iniPath, "Flight", "ExitFlightOnSuperboostRelease", false);
    c.superboostDoubleTap = readBool(iniPath, "Flight", "SuperboostDoubleTap", true);
    c.superboostFreezeSeconds = readFloat(iniPath, "Flight", "SuperboostFrozenTimeSec", 1.0f);
    c.cameraShakeEnabled = readBool(iniPath, "Effects", "CameraShakeEnabled", true);
    c.landingShockwaveEnabled = readBool(iniPath, "Effects", "LandingShockwaveEnabled", true);
    c.sonicBoomEnabled = readBool(iniPath, "Effects", "SonicBoomEnabled", true);

    c.hoverSpeed = std::max(0.1f, c.hoverSpeed);
    c.boostSpeed = std::max(c.hoverSpeed, c.boostSpeed);
    c.superboostSpeed = std::max(c.boostSpeed, c.superboostSpeed);
    c.accelerationRate = std::clamp(c.accelerationRate, 0.1f, 50.0f);
    c.brakingRate = std::clamp(c.brakingRate, 0.1f, 50.0f);
    c.hoverDragRate = std::clamp(c.hoverDragRate, 0.1f, 20.0f);
    c.boostDragRate = std::clamp(c.boostDragRate, 0.1f, 20.0f);
    c.turnRate = std::clamp(c.turnRate, 0.1f, 20.0f);
    c.takeoffDuration = std::clamp(c.takeoffDuration, 0.1f, 1.0f);
    c.takeoffImpulse = std::max(0.0f, c.takeoffImpulse);
    c.superboostCollisionRadius = std::clamp(c.superboostCollisionRadius, 0.2f, 1.5f);
    c.superboostDoubleTapWindow = std::clamp(c.superboostDoubleTapWindow, 0.1f, 2.0f);
    c.collisionClearance = std::clamp(c.collisionClearance, 0.2f, 10.0f);
    c.superboostFreezeSeconds = std::clamp(c.superboostFreezeSeconds, 0.0f, 5.0f);
    return c;
}
} // namespace superman
