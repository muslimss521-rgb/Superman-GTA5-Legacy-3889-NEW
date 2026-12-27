#pragma once
#include <windows.h>
#include <algorithm>
#include <charconv>
#include <cmath>
#include <string>
#include <system_error>

namespace superman::ini {

// Используем путь именно к ASI. Текущий каталог GTA и каталог модуля могут различаться.
// W-варианты WinAPI сохраняют кириллицу в пути к игре.
inline std::wstring iniPath(HMODULE module) {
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
        if (result.ec != std::errc{} || result.ptr != end || !std::isfinite(v)) {
            OutputDebugStringW(key);
            return fallback;
        }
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

    std::string read(const wchar_t* key, bool upper = true) const {
        wchar_t data[128]{};
        const auto count = GetPrivateProfileStringW(name_, key, L"", data, 128, path_.c_str());
        if (count >= 127) return {};
        std::string value;
        for (wchar_t ch : data) {
            if (!ch || ch == L';' || ch == L'#') break;
            if (ch > 127) return {};
            if (upper && ch >= L'a' && ch <= L'z') ch = static_cast<wchar_t>(ch - L'a' + L'A');
            value.push_back(static_cast<char>(ch));
        }
        value.erase(0, value.find_first_not_of(" \t"));
        if (!value.empty()) value.erase(value.find_last_not_of(" \t") + 1);
        return value;
    }
private:
    const std::wstring& path_;
    const wchar_t* name_;
};
} // namespace superman::ini
