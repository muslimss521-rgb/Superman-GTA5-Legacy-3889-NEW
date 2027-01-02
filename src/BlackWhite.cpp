#include "platform.hpp"
#include "core.hpp"
#include "animation.hpp"
#include "vision.hpp"
#include "effects/events.hpp"
#include "movement.hpp"
#include "impacts.hpp"
#include "combat.hpp"
#include "powers.hpp"
#include "hud.hpp"
#include "effects/update.hpp"

namespace BW {
int heroModel;
struct HeroHealth {
    static constexpr Word getMax=0x15D757606D170C3CULL,setMax=0x166E7CF68597D8B5ULL;
    int original,limit;
    Timer next;
    void start(){
        original=call(getMax,frame.hero);
        if(original<=100||cfg.Effects.HeroHealth<=0)return;
        limit=int(clamp(cfg.Effects.HeroHealth,original,50000));
        int hp=call(GET_ENTITY_HEALTH,frame.hero);
        call(setMax,frame.hero,limit);
        if(hp>100)call(SET_ENTITY_HEALTH,frame.hero,int(clamp(hp+limit-original,101,limit)),0,0);
        next.set(cfg.Effects.RegenIntervalMs);
    }
    void tick(){
        if(!limit||cfg.Effects.RegenAmount<=0||!next.every(int(clamp(cfg.Effects.RegenIntervalMs,20,60000))))return;
        int hp=call(GET_ENTITY_HEALTH,frame.hero);
        if(hp>100&&hp<limit&&call(getMax,frame.hero)==limit)
            call(SET_ENTITY_HEALTH,frame.hero,int(clamp(hp+clamp(cfg.Effects.RegenAmount,0,50000),101,limit)),0,0);
    }
    void restore(){
        if(limit&&exists(frame.hero)&&call(GET_ENTITY_MODEL,frame.hero)==heroModel&&call(getMax,frame.hero)==limit){
            int hp=call(GET_ENTITY_HEALTH,frame.hero);
            call(setMax,frame.hero,original);
            if(hp>100)call(SET_ENTITY_HEALTH,frame.hero,int(clamp(hp-(limit-original),101,original)),0,0);
        }
        *this={};
    }
} heroHealth;
bool enabled,wasInvincible,wasRagdoll;
char path[610];
void disable(){
    if(!enabled)return;
    heroHealth.restore();
    vision.stop();vision.clearFires();powers.change(0);
    Fx::reset();impacts={};carry.drop();carry={};combat.cancel();flight.stop();senses.reset();
    animations.clearUpper();
    for(auto& s:effects)if(s.id)s.release(true);
    for(int i=0;i<4;i++)audio(i);
    if(exists(frame.hero)){
        if(shield!=wasInvincible)call(SET_PLAYER_INVINCIBLE,frame.player,wasInvincible);
        if(cfg.General.NoRagdoll)call(SET_PED_CAN_RAGDOLL,frame.hero,wasRagdoll);
        call(SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER,frame.player,1.f);
    }
    for(auto& timer:cooldown)timer={};
    enabled=false;
}
void enable(){
    heroModel=call(GET_ENTITY_MODEL,frame.hero);
    heroHealth.start();
    wasInvincible=call(GET_PLAYER_INVINCIBLE,frame.player);
    wasRagdoll=call(CAN_PED_RAGDOLL,frame.hero);
    combat={};combat.enabled=true;
    powers={};powers.queued=Actions;vision={};flight={};
    loaded(clip(cfg.Animations.GroundPound).dict);
    vision.index=int(clamp(cfg.Lasers.Default,1,5))-1;
    frame.rx=frame.ry=.5f;
    shield=cfg.General.Invincible||wasInvincible;
    if(shield!=wasInvincible)call(SET_PLAYER_INVINCIBLE,frame.player,shield);
    if(cfg.General.NoRagdoll)call(SET_PED_CAN_RAGDOLL,frame.hero,0);
    for(auto& list:pool)list.loaded=false;
    logLine(call(DOES_ANIM_DICT_EXIST,v4Dict)?"Flight V4 registered":"Flight V4 missing, using legacy",v4Dict);
    enabled=true;notify("BlackWhite BW72 ON");
}
void updateMod(bool startup){
    int hero=call(PLAYER_PED_ID);
    if(enabled&&(frame.hero!=hero||!living(hero)||heroModel!=call(GET_ENTITY_MODEL,hero))){
        logLine("Disabling",frame.hero!=hero?"ped changed":!living(hero)?"death":"model changed");
        disable();
    }
    frame.hero=hero;frame.player=call(PLAYER_ID);
    DWORD process=0;GetWindowThreadProcessId(GetForegroundWindow(),&process);
    bool focus=process==GetCurrentProcessId()&&!call(IS_PAUSE_MENU_ACTIVE);
    input.poll(focus,enabled,flight.air);
    if(!living(hero))return;
    if(input.tap[Toggle]&&input.key(162)){
        if(!prepare(path)){
            logLine("Reload failed, retaining active profile",path);notify("INI error");
        }else{
            bool active=enabled;
            auto heat=vision.heat;auto breath=powers.breath;
            int index=vision.index;
            bool flying=flight.air;
            V velocity=flight.velocity;
            auto grace=flight.grace;
            bool launchHeld=flight.launchHeld;
            auto shot=vision.shot;auto pulse=vision.pulse;
            bool fighting=combat.enabled;
            Timer remaining[Actions];
            memcpy(remaining,cooldown,sizeof(cooldown));
            disable();commitSettings();
            if(Wake::session)Wake::session->reload();
            if(Impact::current)Impact::current->Reload();
            if(active){
                enable();vision.index=index;vision.heat=heat;powers.breath=breath;
                memcpy(cooldown,remaining,sizeof(cooldown));
                vision.shot=shot;vision.pulse=pulse;combat.enabled=fighting;
                if(flying){
                    flight.air=true;flight.velocity=velocity;flight.grace=grace;flight.launchHeld=launchHeld;
                    flight.rotation.start();
                    call(SET_ENTITY_HAS_GRAVITY,hero,0);
                    audio(1,"flight_loop",cfg.Sound.FlightVolume);
                }
            }
            notify("BlackWhite INI OK");
        }
        return;
    }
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
        flight.motion={};flight.resetRun();
        // Preserve the flight mode, discard partially entered gestures on pause.
        flight.boost.hold=flight.boost.nextShift=flight.boost.nextBack={};
        flight.boost.exitPending=false;
        vision.stop();powers.change(0);powers.queued=Actions;Fx::reset();
        Fx::fx.wasSuper=flight.air&&supersonic(flight.current)&&frame.actual.length()>=343.f;
        senses.close();senses.timeMode(false);
        if(flight.charging){flight.charging=false;flight.request(State::Grounded);}
        combat.cancel();
        if(flight.air)move(hero,{});
        return;
    }

    heroHealth.tick();
    for(auto& s:effects)if(s.id)s.release(false);
    if(cfg.General.InfiniteStamina)call(RESTORE_PLAYER_STAMINA,frame.player,1.f);
    if(cfg.General.NoWantedLevel)call(CLEAR_PLAYER_WANTED_LEVEL,frame.player);
    if(input.tap[ToggleShield]){
        shield=!shield;
        call(SET_PLAYER_INVINCIBLE,frame.player,shield);
        notify(shield?"Invincible ON":"Invincible OFF");
    }
    frame.update();
    if(input.down[Telescope])Fx::fx.chase.close();
    senses.sight();
    Fx::fx.chase.update();
    senses.bullets();
    loaded(cfg.Flight.HoverDict);
    if(call(DOES_ANIM_DICT_EXIST,v4Dict))loaded(v4Dict);
    if(combat.enabled||input.down[HeatVision])call(DISABLE_PLAYER_FIRING,frame.player,1);
    bool busy=combat.tick();
    if(!busy){flight.tick();carry.tick();impacts.tick();}
    else{
        flight.resetRun();
        if(flight.current!=State::SpecialAction)flight.OnEnter(State::SpecialAction);
    }
    V beforeMotion=frame.pos;
    flight.finishMotion(!busy&&!carry.id);
    V correction=frame.pos-beforeMotion;
    Fx::fx.chase.syncMotion(correction);
    bool free=!busy&&!carry.id;
    vision.tick(free&&input.down[HeatVision]&&!slow,combat.target,flight.ownsBody());
    powers.tick(free&&!vision.active&&!slow);
    Fx::tick(correction);
    drawHud();
}
void tick(bool startup){
    updateMod(startup);
    // Use the final ownership decision, including takeoff, reload and loss of focus.
    if(enabled)flight.guardFlight();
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
    logLine("BlackWhite BW72 ready. Flight dictionary:",cfg.Flight.HoverDict);
    Wake::Session waterWake(directory);
    Impact::Session landingImpact(waterWake.file);
    logLine("Optional beam pack:",cfg.Lasers.BeamDlcName);
    logLine("Flight FX renderer",Screen::status());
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
        Screen::attach(hook);
        api.subscribe(h,script);
    }else if(reason==0&&api.remove){
        Screen::detach();
        api.remove(h);
    }
    return 1;
}
#endif
