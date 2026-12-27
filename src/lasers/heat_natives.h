#pragma once
#include "main.h"

// Только для ASI. SDK остаётся без изменений. Запись в отображённую память
// не требует открывать файл на каждый луч или треугольник.
#ifdef SUPERMAN_HEAT_TRACE
#include <string>
#include <cstring>

namespace superman::heat::trace {
inline char* record = nullptr;

inline void closeLog() noexcept {
    if (record) UnmapViewOfFile(record);
    record = nullptr;
}

inline void openLog(const std::wstring& ini) {
    closeLog();
    if (ini.empty()) return;
    const auto path = ini.substr(0,ini.find_last_of(L"\\/")+1) + L"Superman.heat.log";
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ,
                              nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    constexpr char header[] = "Heat Vision\r\nLast call 0x0000000000000000 pending\r\n"
                              "Last model: -------- handle=0x00000000\r\n";
    HANDLE map = CreateFileMappingW(file,nullptr,PAGE_READWRITE,0,sizeof(header)-1,nullptr);
    CloseHandle(file);
    if (!map) return;
    record = static_cast<char*>(MapViewOfFile(map,FILE_MAP_WRITE,0,0,0));
    CloseHandle(map);
    if (record) std::memcpy(record,header,sizeof(header)-1);
}

inline void begin(UINT64 hash) {
    if (record) {
        constexpr size_t offset = sizeof("Heat Vision\r\nLast call 0x")-1;
        for (int i = 0; i < 16; ++i)
            record[offset+i] = "0123456789ABCDEF"[(hash >> (60-4*i)) & 15];
        std::memcpy(record+offset+17,"pending",7);
    }
    ::nativeInit(hash);
}

inline PUINT64 finish() {
    PUINT64 result = ::nativeCall();
    if (record) std::memcpy(record+sizeof("Heat Vision\r\nLast call 0x0000000000000000 ")-1,"done   ",7);
    return result;
}
} // namespace superman::heat::trace

#define nativeInit(hash) ::superman::heat::trace::begin(hash)
#define nativeCall() ::superman::heat::trace::finish()
#include "nativeCaller.h"
#undef nativeCall
#undef nativeInit
#endif

#include "natives.h"

namespace superman::heat {
// Контекст записывается до nativeInit, чтобы даже при исключении в игре
// отличить проверку владельца от проверки цели или повторной валидации.
inline Hash checkedModel(Entity id, const char (&source)[9]) {
#ifdef SUPERMAN_HEAT_TRACE
    if (trace::record) {
        constexpr size_t offset = sizeof("Heat Vision\r\nLast call 0x0000000000000000 pending\r\nLast model: ")-1;
        std::memcpy(trace::record+offset,source,8);
        for (int i = 0; i < 8; ++i)
            trace::record[offset+18+i] = "0123456789ABCDEF"[(static_cast<DWORD>(id) >> (28-4*i)) & 15];
    }
#else
    (void)source;
#endif
    return ENTITY::GET_ENTITY_MODEL(id);
}
} // namespace superman::heat
