#include "config/flight_config.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <string>
#include <system_error>

namespace superman {
namespace {

// Используем путь именно к ASI. Текущий каталог GTA и каталог модуля могут различаться.
// W-варианты WinAPI сохраняют кириллицу в пути к игре.
std::wstring iniPath(HMODULE module) {
    if (!module) return {};
    std::wstring path(32768, L'\0');
    const DWORD n = GetModuleFileNameW(module, path.data(), static_cast<DWORD>(path.size()));
    if (n == 0 || n >= path.size()) return {};
    path.resize(n);
    const auto i = path.find_last_of(L"/\\");
    if (i == std::wstring::npos) return {};
    path.resize(i + 1);
    return path + L"Superman.ini";
}

class Section {
public:
    Section(const std::wstring& path, const wchar_t* name) : path_(path), name_(name) {}

    bool flag(const wchar_t* key, bool fallback) const {
        const auto v = read(key);
        if (v == "TRUE" || v == "YES" || v == "ON" || v == "1") return true;
        if (v == "FALSE" || v == "NO" || v == "OFF" || v == "0") return false;
        return fallback;
    }

    float number(const wchar_t* key, float fallback, float low, float high) const {
        const auto s = read(key);
        if (s.empty()) return fallback;
        // from_chars не зависит от локали Windows. Отбрасываем NaN, Inf и хвосты "10abc".
        float v = 0.0f;
        const auto end = s.data() + s.size();
        const auto result = std::from_chars(s.data(), end, v);
        if (result.ec != std::errc{} || result.ptr != end || !std::isfinite(v)) return fallback;
        return std::clamp(v, low, high);
    }

    int binding(const wchar_t* key, int fallback) const {
        const auto v = read(key);
        if (v.size() == 1 && ((v[0] >= 'A' && v[0] <= 'Z') ||
            (v[0] >= '0' && v[0] <= '9'))) return v[0];
        struct Entry { const char* name; int code; };
        constexpr Entry names[] = {
            {"SHIFT", VK_SHIFT}, {"LSHIFT", VK_LSHIFT}, {"RSHIFT", VK_RSHIFT},
            {"ALT", VK_MENU}, {"CTRL", VK_CONTROL}, {"SPACE", VK_SPACE},
            {"LEFT", VK_LEFT}, {"RIGHT", VK_RIGHT}, {"UP", VK_UP}, {"DOWN", VK_DOWN}
        };
        for (auto e : names) if (v == e.name) return e.code;
        const bool hex = v.compare(0, 2, "0X") == 0;
        if (hex || (v.size() > 1 && v[0] == 'F')) {
            int value = 0;
            const auto end = v.data() + v.size();
            const auto result = std::from_chars(v.data() + (hex ? 2 : 1), end, value, hex ? 16 : 10);
            if (result.ec == std::errc{} && result.ptr == end && value > 0) {
                if (hex && value <= 254) return value;
                if (!hex && value <= 24) return VK_F1 + value - 1;
            }
        }
        return fallback;
    }

private:
    std::string read(const wchar_t* key) const {
        wchar_t data[128]{};
        const auto count = GetPrivateProfileStringW(name_, key, L"", data, 128, path_.c_str());
        if (count >= 127) return {};
        std::string value;
        for (wchar_t ch : data) {
            if (!ch || ch == L';' || ch == L'#') break;
            if (ch > 127) return {};
            if (ch >= L'a' && ch <= L'z') ch = static_cast<wchar_t>(ch - L'a' + L'A');
            value.push_back(static_cast<char>(ch));
        }
        value.erase(0, value.find_first_not_of(" \t"));
        if (!value.empty()) value.erase(value.find_last_not_of(" \t") + 1);
        return value;
    }
    const std::wstring& path_;
    const wchar_t* name_;
};
} // namespace

FlightConfig FlightConfig::load(HMODULE module) {
    FlightConfig c;
    const auto path = iniPath(module);
    if (path.empty()) return c;
    const Section f(path, L"Flight"), e(path, L"Effects");
    c.enabled = f.flag(L"Enabled", true) && Section(path, L"General").flag(L"Enabled", true);
    c.toggleKey = f.binding(L"ToggleKey", c.toggleKey);
    c.forwardKey = f.binding(L"ForwardKey", c.forwardKey);
    c.backwardKey = f.binding(L"BackwardKey", c.backwardKey);
    c.leftKey = f.binding(L"LeftKey", c.leftKey);
    c.rightKey = f.binding(L"RightKey", c.rightKey);
    c.boostKey = f.binding(L"BoostKey", c.boostKey);
    c.superboostDoubleTap = f.flag(L"SuperboostDoubleTap", true);
    c.superboostExitOnRelease = f.flag(L"ExitFlightOnSuperboostRelease", c.superboostExitOnRelease);
    c.superboostFreezeSeconds = f.number(L"SuperboostFrozenTimeSec", 1.0f, 0.0f, 3600.0f);
    const float legacySeconds = f.number(L"DoubleTapWindow", 0.8f, 0.1f, 2.0f);
    c.doubleTapWindowMs = static_cast<DWORD>(std::lround(
        f.number(L"DoubleTapWindowMs", legacySeconds * 1000.0f, 100.0f, 2000.0f)));
    c.hoverSpeed = f.number(L"HoverSpeed", 10.0f, 0.1f, 100.0f);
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
