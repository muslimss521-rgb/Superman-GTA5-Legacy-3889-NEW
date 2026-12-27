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
inline constexpr size_t logSize = sizeof(header)-1 + (3+history)*rowSize;

// Сохраняем ещё и последний кадр с вводом, чтобы отпускание W перед
// просмотром файла не уничтожило показания. Никаких записей клавиатуры.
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
// Одна строка телеметрии на последнюю атаку. Нативы здоровья читаем
// только для проверенного NPC. Изменение здоровья не управляет уроном.
struct BeamReport {
    unsigned mode=0, camera=0, pairs=0, contacts=0, allowed=0, calls=0;
    double dose=0, age=0;
    int type=0, before=-1, after=-1, armor=-1, armorAfter=-1;
    Hash model=0, material=0, checkModel=0;
    Entity watch=0, sampled=0;
    const char* reason="idle";
    void issued(Entity id, int kind, Hash hash, float points) {
        dose += points;
        ++calls;
        reason="issued";
#ifdef SUPERMAN_HEAT_TRACE
        if (trace::record && kind==1 && !watch) {
            sampled = watch = id;
            checkModel = hash;
            before = ENTITY::GET_ENTITY_HEALTH(id);
            armor = PED::GET_PED_ARMOUR(id);
        }
#else
        (void)id; (void)kind; (void)hash;
#endif
    }
    void publish() {
#ifdef SUPERMAN_HEAT_TRACE
        if (!trace::record) return;
        if (watch) {
            after = armorAfter = -1;
            if (ENTITY::DOES_ENTITY_EXIST(watch) && ENTITY::IS_ENTITY_A_PED(watch) &&
                checkedModel(watch,"observe ") == checkModel) {
                after = ENTITY::GET_ENTITY_HEALTH(watch);
                armorAfter = PED::GET_PED_ARMOUR(watch);
            }
            watch = 0;
        }
        static DWORD previous = 0;
        static const char* last = nullptr;
        const DWORD now = GetTickCount();
        if (last == reason && now-previous < 200) return;
        last = reason;
        previous = now;
        constexpr size_t length = 2*trace::rowSize;
        auto out = trace::record + trace::logSize-length;
        char buf[length]{};
        std::snprintf(buf,length,"Beam mode=%u camera=%u pairs=%u contacts=%u allowed=%u dose=%.2f calls=%u reason=%s age_ms=%.1f type=%d model=%08X material=%08X sample=%d hp=%d->%d armour=%d->%d",
            mode,camera,pairs,contacts,allowed,dose,calls,reason,age*1000,type,unsigned(model),
            unsigned(material),int(sampled),before,after,armor,armorAfter);
        std::memset(out,' ',length);
        std::memcpy(out,buf,std::min(length-2,std::strlen(buf)));
        out[length-2]=13; out[length-1]=10;
#endif
    }
};
inline BeamReport report;
} // namespace superman::heat
