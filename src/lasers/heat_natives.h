#pragma once
#include "main.h"

// Только для ASI. SDK остаётся без изменений. Запись в отображённую память
// не требует открывать файл на каждый луч или треугольник.
#ifdef SUPERMAN_HEAT_TRACE
#include <string>
#include <cstring>
#include <cstdio>
#include <algorithm>
#include "flight/flight_controller.h"

namespace superman::heat::trace {
inline char* record = nullptr;
inline constexpr char header[] = "Heat Vision\r\nLast call 0x0000000000000000 pending\r\n"
                                 "Last model: -------- handle=0x00000000\r\n";
inline constexpr size_t rowSize = 256;
inline constexpr size_t history = 8;
inline constexpr size_t logSize = sizeof(header)-1 + (4+history)*rowSize;

// Сохраняем ещё и последний кадр с вводом, чтобы отпускание W перед
// просмотром файла не уничтожило показания. Никаких записей клавиатуры.
inline void report(int mode, const char* text) {
    if (!record || mode < 0 || mode >= 3) return;
    auto row = record + sizeof(header)-1 + (1+history+mode)*rowSize;
    std::memset(row,' ',rowSize);
    std::memcpy(row,text,std::min<size_t>(rowSize-2,std::strlen(text)));
    row[rowSize-2] = '\r';
    row[rowSize-1] = '\n';
}

inline void flight(const FlightFrame& f) {
    if (!record || !f.player) return;
    char* now = record + sizeof(header)-1;
    char* last = now + rowSize;
    if (f.tookOff || f.enteredHover) std::memset(last, ' ', history*rowSize);
    auto write = [&](char* row, const char* title) {
        char buf[rowSize]{};
        std::snprintf(buf,sizeof(buf),"%s mode=%s F=%.2f side=%.2f speed=%.2f xy=%.2f dt=%.4f measured=%d along=%.2f cmd=%.2f turn=%.2f guard=%.2f pose=%.2f end=%.2f retry=%d",
            title, f.motion, f.forward, f.side, f.speed, f.horizontal, f.dt, int(f.measured),
            f.progress, f.command, f.afterTurn, f.afterProtection, f.afterPose, f.endSpeed, int(f.retried));
        std::memset(row,' ',rowSize);
        std::memcpy(row,buf,std::min<size_t>(rowSize-2,std::strlen(buf)));
        row[rowSize-2] = '\r';
        row[rowSize-1] = '\n';
    };
    write(now,"Flight");
    if (f.forward != 0.f || f.side != 0.f) {
        // Сначала последний кадр, затем до семи предыдущих кадров с вводом.
        std::memmove(last+rowSize,last,(history-1)*rowSize);
        if (last[rowSize] == 'L') std::memcpy(last+rowSize,"Prev movement",13);
        write(last,"Last movement");
    }
}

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
    HANDLE map = CreateFileMappingW(file,nullptr,PAGE_READWRITE,0,static_cast<DWORD>(logSize),nullptr);
    CloseHandle(file);
    if (!map) return;
    record = static_cast<char*>(MapViewOfFile(map,FILE_MAP_WRITE,0,0,0));
    CloseHandle(map);
    if (record) {
        std::memset(record,' ',logSize);
        std::memcpy(record,header,sizeof(header)-1);
    }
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
