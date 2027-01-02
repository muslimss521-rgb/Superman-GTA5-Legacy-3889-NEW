#pragma once
#include <cmath>
#include <optional>

// BlackWhite resolves ScriptHookV at runtime. Bind the small part of the SDK
// used by WaterWake to that same dispatcher, in a private namespace.
#ifdef BW_TEST
#include "../../tests/wake_profile.hpp"
#elif !defined(_WIN32)
// buildtools/linux.py imports these WinAPI symbols for the x64 cross-build.
using ULONGLONG=unsigned long long;
extern "C" {
ULONGLONG GetTickCount64();
DWORD GetFullPathNameA(Text,DWORD,char*,char**);
DWORD GetPrivateProfileStringA(Text,Text,Text,char*,DWORD,Text);
unsigned GetPrivateProfileIntA(Text,Text,int,Text);
int _stricmp(Text,Text);
}
#endif
namespace BW::Fx {
constexpr Word waveHeight=0xF6829842C06AE524ULL;
constexpr Word modifyWater=0xC443FD757C3BA637ULL;
}
namespace BW::Wake {
using Ped=int;
template<Word id> struct Native {
    template<class... A> int operator()(A... args)const {return call(id,args...);}
};
namespace ENTITY {
    // The flight controller has sampled velocity and applied its late position correction.
    inline bool DOES_ENTITY_EXIST(Ped ped){return ped==frame.hero&&exists(ped);}
    inline V GET_ENTITY_COORDS(Ped,bool){return frame.pos;}
    inline V GET_ENTITY_VELOCITY(Ped){return frame.actual;}
}
namespace WATER {
    // crossing() queried GET_WATER_HEIGHT at this position before any deformation.
    inline bool GET_WATER_HEIGHT(float,float,float,float* z){
        *z=Fx::fx.waveZ;
        return Fx::fx.waveValid;
    }
    inline void MODIFY_WATER(float x,float y,float radius,float offset){
        // BlackWhite's Legacy dispatcher uses world height, then radius.
        // Keep the requested depression relative to the local lake/sea level.
        float level=0;
        if(!call(Fx::waterHeight,x,y,frame.pos.z,&level))level=Fx::fx.waveZ;
        if(std::isfinite(level))call(Fx::modifyWater,x,y,level+offset,radius);
    }
}
namespace GRAPHICS {
    inline constexpr Native<SELECT_PARTICLE> USE_PARTICLE_FX_ASSET{};
    inline constexpr Native<Fx::loopAt> START_PARTICLE_FX_LOOPED_AT_COORD{};
    inline constexpr Native<Fx::loopAlive> DOES_PARTICLE_FX_LOOPED_EXIST{};
    inline constexpr Native<Fx::loopOffsets> SET_PARTICLE_FX_LOOPED_OFFSETS{};
    inline constexpr Native<Fx::loopScale> SET_PARTICLE_FX_LOOPED_SCALE{};
    inline constexpr Native<Fx::loopStop> STOP_PARTICLE_FX_LOOPED{};
}
namespace STREAMING {
    inline constexpr Native<BW::REQUEST_NAMED_PTFX_ASSET> REQUEST_NAMED_PTFX_ASSET{};
    inline constexpr Native<BW::HAS_NAMED_PTFX_ASSET_LOADED> HAS_NAMED_PTFX_ASSET_LOADED{};
    inline constexpr Native<Fx::unloadPack> REMOVE_NAMED_PTFX_ASSET{};
}
namespace AUDIO {
    inline constexpr Native<0x2F844A8B08D76685ULL> REQUEST_SCRIPT_AUDIO_BANK{};
    inline constexpr Native<0x77ED170667F50170ULL> RELEASE_NAMED_SCRIPT_AUDIO_BANK{};
    inline constexpr Native<0x430386FE9BF80B45ULL> GET_SOUND_ID{};
    inline constexpr Native<0x353FC880830B88FAULL> RELEASE_SOUND_ID{};
    inline constexpr Native<0x8D8686B622B88120ULL> PLAY_SOUND_FROM_COORD{};
    inline constexpr Native<0xE65F427EB70AB1EDULL> PLAY_SOUND_FROM_ENTITY{};
    inline constexpr Native<0xAD6B3148A78AE9B6ULL> SET_VARIABLE_ON_SOUND{};
    inline constexpr Native<0xFCBDCE714A7C88E5ULL> HAS_SOUND_FINISHED{};
    inline constexpr Native<0xA3B0C41BA5CC0BB5ULL> STOP_SOUND{};
}
}
#define BW_EMBEDDED_WATER_WAKE
#include "../WaterWake.hpp"
#undef BW_EMBEDDED_WATER_WAKE

namespace BW::Wake {
// The owner lives on the script stack. No native calls from a DLL destructor.
struct Session;
Session* session=nullptr;
struct Session {
    std::optional<WaterWake> boat;
    char file[610]{};
    explicit Session(Text folder){
        if(strlen(folder)+sizeof "Superman.ini"<=sizeof file)sprintf(file,"%sSuperman.ini",folder);
        session=this;
        reload();
    }
    ~Session(){session=nullptr;}
    void reload(){
        boat.reset();
        char keys[128]{};
        // A pre-BW71 installation with no section keeps the original YPT wake.
        if(GetPrivateProfileStringA("WaterWakeEffect",nullptr,"",keys,sizeof keys,file))
            boat.emplace(file);
        logLine("BW71 WaterWake",!boat?"BW70 YPT":boat->Config().Enabled?"core wash + bow":"disabled");
    }
};
inline WaterWake* current(){
    return session&&session->boat?&*session->boat:nullptr;
}
}
