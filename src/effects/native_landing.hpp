#pragma once
// The ASI already owns one ScriptHookV dispatcher. Bind the SDK operations
// used by the standalone module to that dispatcher on the same script thread.
namespace BW::Impact {
using Ped=int;
using Entity=int;
using Wake::Native;
#ifdef BW_TEST
using Wake::GetFullPathNameA;
using Wake::GetPrivateProfileStringA;
using Wake::GetPrivateProfileIntA;
using Wake::_stricmp;
#endif
inline int worldGetAllVehicles(int* out,int n){return enumerate(1,out,n);}
inline int worldGetAllPeds(int* out,int n){return enumerate(0,out,n);}
namespace STREAMING=Wake::STREAMING;
namespace ENTITY {
    inline constexpr Native<BW::DOES_ENTITY_EXIST> DOES_ENTITY_EXIST{};
    inline constexpr Native<BW::IS_ENTITY_DEAD> IS_ENTITY_DEAD{};
    inline constexpr Native<BW::IS_ENTITY_A_VEHICLE> IS_ENTITY_A_VEHICLE{};
    inline constexpr Native<BW::IS_ENTITY_A_PED> IS_ENTITY_A_PED{};
    inline constexpr Native<BW::FREEZE_ENTITY_POSITION> FREEZE_ENTITY_POSITION{};
    inline constexpr Native<isInAir> IS_ENTITY_IN_AIR{};
    inline constexpr Native<0xCFB0A0D8EDD145A3ULL> IS_ENTITY_IN_WATER{};
    inline constexpr Native<0x1218E6886D3D8327ULL> IS_ENTITY_STATIC{};
    inline constexpr Native<BodyImpacts::applyForce> APPLY_FORCE_TO_ENTITY{};
    inline V GET_ENTITY_COORDS(Entity e,bool flag){
        return e==frame.hero?frame.pos:vector(BW::GET_ENTITY_COORDS,e,flag);
    }
    inline V GET_ENTITY_VELOCITY(Entity e){
        return e==frame.hero?frame.actual:vector(BW::GET_ENTITY_VELOCITY,e);
    }
}
namespace PED {
    inline constexpr Native<BW::IS_PED_A_PLAYER> IS_PED_A_PLAYER{};
    inline constexpr Native<BW::IS_PED_IN_ANY_VEHICLE> IS_PED_IN_ANY_VEHICLE{};
    inline constexpr Native<BW::SET_PED_TO_RAGDOLL> SET_PED_TO_RAGDOLL{};
    inline constexpr Native<0x67722AEB798E5FABULL> IS_PED_ON_VEHICLE{};
}
namespace VEHICLE {
    inline constexpr Native<0x22AC59A870E6A669ULL> IS_VEHICLE_SEAT_FREE{};
}
namespace MISC {
    inline constexpr Native<0xC906A7DAB05C8D2BULL> GET_GROUND_Z_FOR_3D_COORD{};
    inline constexpr Native<0x9CD27B0045628463ULL> GET_GAME_TIMER{};
}
namespace GRAPHICS {
    using Wake::GRAPHICS::USE_PARTICLE_FX_ASSET;
    inline constexpr Native<BW::START_PARTICLE_FX_NON_LOOPED_AT_COORD> START_PARTICLE_FX_NON_LOOPED_AT_COORD{};
    inline constexpr Native<Fx::GroundBreaks::addDecal> ADD_DECAL{};
    inline constexpr Native<Fx::GroundBreaks::decalAlive> IS_DECAL_ALIVE{};
    inline constexpr Native<Fx::GroundBreaks::removeDecal> REMOVE_DECAL{};
}
namespace CAM {
    inline constexpr Native<BW::SHAKE_GAMEPLAY_CAM> SHAKE_GAMEPLAY_CAM{};
}
namespace AUDIO {
    template<class... A> void PLAY_SOUND_FROM_COORD(A... args){
        if(cfg.Sound.Enabled)Wake::AUDIO::PLAY_SOUND_FROM_COORD(args...);
    }
}
}
#define BW_EMBEDDED_LANDING_IMPACT
#include "../LandingImpact.hpp"
#undef BW_EMBEDDED_LANDING_IMPACT

namespace BW::Impact {
LandingImpact* current=nullptr;
struct Session {
    LandingImpact plugin;
    explicit Session(Text file):plugin(file){
        current=&plugin;
        logLine("BW72 LandingImpact",plugin.Config().Enabled?"ready":"disabled");
    }
    ~Session(){current=nullptr;}
};
bool installed(){return current!=nullptr;}
bool hard(float speed){
    if(!current)return speed>=cfg.Landing.ShockwaveMinSpeed;
    return speed>current->Config().MinImpactSpeed||current->PeakSpeed()>current->Config().MinImpactSpeed;
}
}
