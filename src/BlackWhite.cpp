#include "platform.hpp"
#include "core.hpp"
#include "vision.hpp"
#include "movement.hpp"
#include "combat.hpp"
#include "powers.hpp"
#include "hud.hpp"

namespace BW {
bool enabled,wasInvincible,wasRagdoll;
char path[610];
void disable(){
    if(!enabled)return;
    vision.stop();vision.clearFires();powers.change(0);carry.drop();combat.cancel();flight.stop();senses.reset();
    hands.stop();body.stop();
    for(auto& s:effects)if(s.id)s.release(true);
    for(int i=0;i<4;i++)audio(i);
    if(exists(frame.hero)){
        if(cfg.General.Invincible)call(SET_PLAYER_INVINCIBLE,frame.player,wasInvincible);
        if(cfg.General.NoRagdoll)call(SET_PED_CAN_RAGDOLL,frame.hero,wasRagdoll);
        call(SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER,frame.player,1.f);
    }
    for(auto& timer:cooldown)timer={};
    enabled=false;
}
void enable(){
    wasInvincible=call(GET_PLAYER_INVINCIBLE,frame.player);
    wasRagdoll=call(CAN_PED_RAGDOLL,frame.hero);
    combat={};combat.enabled=true;
    powers={};powers.queued=Actions;vision={};flight={};
    vision.index=int(clamp(cfg.Lasers.Default,1,5))-1;
    frame.rx=frame.ry=.5f;
    if(cfg.General.Invincible)call(SET_PLAYER_INVINCIBLE,frame.player,1);
    if(cfg.General.NoRagdoll)call(SET_PED_CAN_RAGDOLL,frame.hero,0);
    enabled=true;notify("BlackWhite ON");
}
void tick(bool startup){
    int hero=call(PLAYER_PED_ID);
    if(enabled&&(frame.hero!=hero||!living(hero)))disable();
    frame.hero=hero;frame.player=call(PLAYER_ID);
    DWORD process=0;GetWindowThreadProcessId(GetForegroundWindow(),&process);
    bool focus=process==GetCurrentProcessId()&&!call(IS_PAUSE_MENU_ACTIVE);
    input.poll(focus,enabled);
    if(!living(hero))return;
    if(input.tap[Toggle]){
        if(enabled){disable();notify("BlackWhite OFF");}
        else {
            if(!configure(path))logLine("Invalid profile, retaining last valid settings:",path);
            enable();
        }
    }else if(startup&&cfg.General.StartEnabled&&!enabled)enable();
    if(!enabled){
        if(cfg.General.Notifications&&notice.busy())label(message,.39f,.83f,.44f);
        return;
    }
    if(!focus){
        vision.stop();powers.change(0);senses.close();senses.timeMode(false);
        if(flight.air)move(hero,{});
        return;
    }
    for(auto& list:pool)list.loaded=false;
    for(auto& s:effects)if(s.id)s.release(false);
    if(cfg.General.InfiniteStamina)call(RESTORE_PLAYER_STAMINA,frame.player,1.f);
    if(cfg.General.NoWantedLevel)call(CLEAR_PLAYER_WANTED_LEVEL,frame.player);
    frame.update();senses.sight();senses.bullets();
    loaded(cfg.Flight.HoverDict);
    if(combat.enabled||input.down[HeatVision])call(DISABLE_PLAYER_FIRING,frame.player,1);
    bool busy=combat.tick();
    if(!busy){flight.tick();carry.tick();}
    bool free=!busy&&!carry.id;
    vision.tick(free&&input.down[HeatVision]&&!slow,combat.target,flight.air);
    powers.tick(free&&!vision.active&&!slow);
    drawHud();
}
#ifndef BW_TEST
void script(){
    unsigned n=GetModuleFileNameA(module,directory,sizeof(directory));
    if(!n||n>=sizeof(directory))return;
    char* slash=strrchr(directory,'\\');if(!slash)return;
    slash[1]=0;sprintf(path,"%sBlackWhite.ini",directory);
    if(!configure(path)){
        logLine("Missing or incomplete profile:",path);
        do{scriptWait(1500);}while(!configure(path));
    }
    logLine("BlackWhite ready. Flight dictionary:",cfg.Flight.HoverDict);
    logLine("Optional beam pack:",cfg.Lasers.BeamDlcName);
    bool first=true;Time last=GetTickCount();
    for(;;){
        now=GetTickCount();dt=clamp(float(now-last)*.001f,.001f,.1f);last=now;
        tick(first);first=false;scriptWait(0);
    }
}
#endif
}
#ifndef BW_TEST
#ifndef _WIN32
extern "C" HMODULE GetModuleHandleA(Text);
extern "C" void* GetProcAddress(HMODULE,Text);
#endif
template<class T> bool bind(HMODULE dll,T& out,Text name){
    auto p=GetProcAddress(dll,name);
    static_assert(sizeof(out)==sizeof(p));
    memcpy(&out,&p,sizeof(p));return p!=nullptr;
}
extern "C" int DllMain(HMODULE h,
#ifdef _WIN32
DWORD reason,
#else
unsigned reason,
#endif
void*){
    using namespace BW;
    if(reason==1){
        module=h;
        HMODULE hook=GetModuleHandleA("ScriptHookV.dll");
        if(!hook||
            !bind(hook,api.begin,"?nativeInit@@YAX_K@Z")||
            !bind(hook,api.push,"?nativePush64@@YAX_K@Z")||
            !bind(hook,api.finish,"?nativeCall@@YAPEA_KXZ")||
            !bind(hook,api.subscribe,"?scriptRegister@@YAXPEAUHINSTANCE__@@P6AXXZ@Z")||
            !bind(hook,api.remove,"?scriptUnregister@@YAXPEAUHINSTANCE__@@@Z")||
            !bind(hook,api.peds,"?worldGetAllPeds@@YAHPEAHH@Z")||
            !bind(hook,api.cars,"?worldGetAllVehicles@@YAHPEAHH@Z")||
            !bind(hook,api.objects,"?worldGetAllObjects@@YAHPEAHH@Z"))return 0;
        api.subscribe(h,script);
    }else if(reason==0&&api.remove)api.remove(h);
    return 1;
}
#endif
