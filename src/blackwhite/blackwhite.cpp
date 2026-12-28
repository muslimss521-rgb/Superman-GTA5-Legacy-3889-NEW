// Standalone BlackWhite ScriptHookV script, story mode.
#if defined(_MSC_VER) && !defined(BW_HOST)
#include <main.h>
#include <mmsystem.h>
#else
#include "platform.h"
#endif
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
namespace bw {
using U64=unsigned long long;
using Str=const char*;
using U=unsigned;
#include "ids.inc"
static HMODULE module;
static char path[512],base[512],opt[4096];
static void copy(char*d,Str s,int cap){int i=0;while(i+1<cap&&s[i]){d[i]=s[i];++i;}d[i]=0;}
static bool eq(Str a,Str b){return strcmp(a,b)==0;}
static float limit(float x,float low,float high){return x<low?low:x>high?high:x;}
static int bound(int x,int a,int b){return x<a?a:x>b?b:x;}
static Str get(Str s,Str k,Str def){
    GetPrivateProfileStringA(s,k,def,opt,sizeof(opt),path);
    int i=0;while(opt[i]&&opt[i]!=';')++i;
    while(i&&opt[i-1]==' ')--i;
    opt[i]=0;return opt;
}
static void readOption(int& x,Str s,Str k,Str v){x=int(strtol(get(s,k,v),0,0));}
static void readOption(float& x,Str s,Str k,Str v){x=float(atof(get(s,k,v)));if(!(x>=-1e6f&&x<=1e6f))x=float(atof(v));}
static void readOption(bool& x,Str s,Str k,Str v){char b=*get(s,k,v);x=b=='1'||b=='t'||b=='T'||b=='y'||b=='Y';}
template<int N> static void readOption(char (&x)[N],Str s,Str k,Str v){copy(x,get(s,k,v),N);}
#include "settings.inc"
struct V {
    float x,y,z;
    V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
    V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
    V operator*(float f)const{return{x*f,y*f,z*f};}
    float dot(V b)const{return x*b.x+y*b.y+z*b.z;}
    float len()const{return float(sqrt(double(dot(*this))));}
    V unit()const{float l=len();return l>.00001f?(*this)*(1/l):V{};}
    V cross(V b)const{return{y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
};
// Native vectors use three eight-byte slots, including for probe output.
struct NV{float x;U a;float y;U b;float z;U c;V vec()const{return{x,y,z};}};
static float sn(float v){return float(sin(double(v)));}
static float cs(float v){return float(cos(double(v)));}
constexpr float rad=.01745329252f;
constexpr V up{0,0,1};
template<class T> static void push(T x){nativePush64((U64)x);}
static void push(float f){U x;memcpy(&x,&f,4);nativePush64(x);}
static void push(V a){push(a.x);push(a.y);push(a.z);}
template<class... A> static U64* raw(U64 h,A... a){nativeInit(h);(push(a),...);return nativeCall();}
template<class... A> static int n(U64 h,A... a){auto r=raw(h,a...);return r?int(*r):0;}
template<class... A> static float f(U64 h,A... a){auto r=raw(h,a...);float v=0;if(r)memcpy(&v,r,4);return v;}
template<class... A> static V vec(U64 h,A... a){auto r=raw(h,a...);return r?((NV*)r)->vec():V{};}
static U now; static float dt;
static bool due(U t){return !t||int(now-t)>=0;}
static bool every(U& t,int ms){if(!due(t))return false;t=now+bound(ms,0,3600000);return true;}
static int ped,player,carried,locked,camera,selected;
static bool enabled,air,sonic,combat,slow,xray,hearing,beamOn,wasInvincible,wasRagdoll;
static V pos,cam,rot,forward,right,aim,eye,velocity;
static float rx=.5f,ry=.5f,zoom,fallSpeed;
static int entities[1536],count,peds,cars;
static U scanAt,cd[8],breathUntil,breathStart;
static bool exists(int e){return e&&n(DOES_ENTITY_EXIST,e);}
static bool alive(int e){return exists(e)&&!n(IS_ENTITY_DEAD,e,0);}
static V position(int e){return vec(GET_ENTITY_COORDS,e,1);}
static bool npc(int e){return n(IS_ENTITY_A_PED,e)&&!n(IS_PED_A_PLAYER,e);}
static bool car(int e){return n(IS_ENTITY_A_VEHICLE,e);}
static void speed(int e,V v){n(SET_ENTITY_VELOCITY,e,v);}
static void shove(int e,V v){
    if(npc(e))n(SET_PED_TO_RAGDOLL,e,800,1400,0,0,0,0);
    speed(e,v);
}
static void scan(){
    if(!every(scanAt,100))return;
    peds=bound(worldGetAllPeds(entities,512),0,512);
    cars=peds+bound(worldGetAllVehicles(entities+peds,512),0,512);
    count=cars+bound(worldGetAllObjects(entities+cars,512),0,512);
}
template<class Fn> static void nearby(V centre,float radius,int from,int end,Fn fn){
    for(int i=from;i<end;i++){
        int e=entities[i];if(!e||e==ped||e==carried||!exists(e))continue;
        V delta=position(e)-centre;
        if(delta.dot(delta)<=radius*radius)fn(e,delta);
    }
}
static bool keys[256],prev[256],pad;
static bool down(int k,int c=-1){return (k>0&&k<256&&keys[k])||(pad&&c>=0&&n(IS_DISABLED_CONTROL_PRESSED,0,c));}
static bool edge(int k,int c=-1){return (k>0&&k<256&&keys[k]&&!prev[k])||(pad&&c>=0&&n(IS_DISABLED_CONTROL_JUST_PRESSED,0,c));}
#define HOLD(k) down(Keys.k,Controller.k)
#define PRESS(k) edge(Keys.k,Controller.k)
static bool cooldown(int id,int ms){return !Cooldowns.Enabled||every(cd[id],ms);}
static void notify(Str s){if(General.Notifications){n(_SET_NOTIFICATION_TEXT_ENTRY,"STRING");n(_ADD_TEXT_COMPONENT_STRING,s);n(_DRAW_NOTIFICATION,0,0);}}
static void text(float x,float y,Str s){
    n(SET_TEXT_SCALE,0.f,General.HudScale);n(SET_TEXT_COLOUR,245,248,255,235);n(SET_TEXT_OUTLINE);
    n(_SET_TEXT_ENTRY,"STRING");n(_ADD_TEXT_COMPONENT_STRING,s);n(_DRAW_TEXT,x,y);
}
static void rect(float x,float y,float a,float b,int r,int g,int blue,int alpha=220){n(DRAW_RECT,x,y,a,b,r,g,blue,alpha,0);}
static void line(V a,V b,int r,int g,int blue,int alpha=255){n(DRAW_LINE,a,b,r,g,blue,alpha);}
static void light(V a,float size,int r,int g,int b,float power=1.f){if(size>0)n(DRAW_LIGHT_WITH_RANGE,a,r,g,b,size,power);}
static void glow(V a,float s,int r,int g,int b,int alpha){
    if(s>0)n(DRAW_MARKER,28,a,V{},V{},V{s,s,s},r,g,b,alpha,0,0,2,0,0,0,0);
}
static void fx(Str asset,Str name,V at,float scale,float r=1,float g=1,float b=1){
    if(!*asset||!*name||scale<=0)return;
    if(!n(HAS_NAMED_PTFX_ASSET_LOADED,asset)){n(REQUEST_NAMED_PTFX_ASSET,asset);return;}
    n(_SET_PTFX_ASSET_NEXT_CALL,asset);n(SET_PARTICLE_FX_NON_LOOPED_COLOUR,r,g,b);
    n(START_PARTICLE_FX_NON_LOOPED_AT_COORD,name,at,V{},scale,0,0,0);
}
static void post(Str s,bool on){if(*s){if(on)n(_START_SCREEN_EFFECT,s,0,1);else n(_STOP_SCREEN_EFFECT,s);}}
static void shake(float a){if(a>0)n(SHAKE_GAMEPLAY_CAM,"SMALL_EXPLOSION_SHAKE",a);}
static void explode(V a,int type,float damage){if(type>=0)n(ADD_EXPLOSION,a,type,damage,1,0,0.f,0);}
static void wave(V centre,float radius,float force,float lift,int type=-1,float amplitude=0){
    nearby(centre,radius,0,cars,[&](int e,V d){shove(e,d.unit()*force+up*lift);});
    explode(centre,type,0.f);shake(amplitude);
}
static char soundPath[1024],command[1200],channels[4][64];
static void sound(int ch,Str name,bool loop=false){
    if(loop&&eq(channels[ch],name))return;
    if(*channels[ch]){sprintf(command,"close bw%d",ch);mciSendStringA(command,0,0,0);channels[ch][0]=0;}
    if(!Sound.Enabled||!*name)return;
    copy(channels[ch],name,64);
    sprintf(soundPath,"%s%s\\%s.wav",base,Sound.Folder,name);
    if(GetFileAttributesA(soundPath)==0xffffffffu)return;
    sprintf(command,"open \"%s\" type waveaudio alias bw%d",soundPath,ch);
    if(mciSendStringA(command,0,0,0))return;
    float gain=ch==1?Sound.FlightVolume:ch==2?Sound.BeamVolume:Sound.EffectVolume;
    sprintf(command,"setaudio bw%d volume to %d",ch,int(1000*limit(gain*Sound.MasterVolume,0,1)));mciSendStringA(command,0,0,0);
    sprintf(command,"play bw%d%s",ch,loop?" repeat":"");mciSendStringA(command,0,0,0);
}
struct Clip{char dict[128],name[128],other[128];int impact;};
static Str part(Str a,char* out){
    int i=0;while(*a==' ')a++;
    while(*a&&*a!='|'&&*a!=','){if(i<127)out[i++]=*a;a++;}
    out[i]=0;return *a?a+1:a;
}
static Clip parse(Str spec,int index=0){
    Clip c{};int total=1;for(Str p=spec;*p;p++)if(*p==',')total++;
    index%=total;while(index)if(*spec++==',')--index;
    spec=part(spec,c.dict);spec=part(spec,c.name);part(spec,c.other);c.impact=atoi(c.other);return c;
}
static bool ready(Str d){if(!*d)return false;if(n(HAS_ANIM_DICT_LOADED,d))return true;n(REQUEST_ANIM_DICT,d);return false;}
static bool animate(int e,Str d,Str a,int flags,int duration=-1){
    if(!*a||!ready(d))return false;
    if(!n(IS_ENTITY_PLAYING_ANIM,e,d,a,3))n(TASK_PLAY_ANIM,e,d,a,8.f,-6.f,duration,flags,1.f,0,0,0);
    return true;
}
static void play(Str spec,int duration=750,int flags=48){Clip c=parse(spec);animate(ped,c.dict,c.name,flags,duration);}
static void stop(Str d,Str a){if(*d&&*a&&n(IS_ENTITY_PLAYING_ANIM,ped,d,a,3))n(STOP_ANIM_TASK,ped,d,a,-5.f);}
static void stopSpec(Str s){Clip c=parse(s);stop(c.dict,c.name);}
struct Hit{V point;int entity;bool hit;};
static Hit ray(V a,V b){
    int handle=n(SYNC_PROBE,a,b,511,ped,7);
    int contact=0,e=0;NV end{},normal{};
    int state=n(_GET_RAYCAST_RESULT,handle,&contact,&end,&normal,&e);
    return state==2&&contact?Hit{end.vec(),e,true}:Hit{b,0,false};
}

// Transient state is keyed by both handle and model to avoid stale handles.
struct Status{int e,model,alpha;U thaw,emp,ash;bool frozen,permanent,electric,motor,siren;U limbs;V pins[4];};
static Status effects[384];
static Status* state(int e){
    int model=n(GET_ENTITY_MODEL,e);Status* freeSlot=nullptr;
    for(auto& s:effects){
        if(s.e==e&&s.model==model)return &s;
        if(!s.e&&!freeSlot)freeSlot=&s;
    }
    if(freeSlot){*freeSlot={};freeSlot->e=e;freeSlot->model=model;}
    return freeSlot;
}
static void freeze(int e,bool permanent,bool limb,V contactPoint={}){
    if(!exists(e)||e==ped)return;
    auto s=state(e);if(!s)return;
    if(!s->frozen){n(FREEZE_ENTITY_POSITION,e,1);s->frozen=true;}
    s->permanent|=permanent;s->thaw=now+FreezeBreath.FreezeDurationMs;
    if(limb&&npc(e)){
        // Cryo does not deal bullet damage. Select the nearest joint to the actual ray contact.
        constexpr int bones[4][3]={{18905,61163,45509},{57005,28252,40269},{14201,63931,58271},{52301,36864,51826}};
        float best=.36f;int limbIndex=-1;
        for(int i=0;i<4;i++)for(int bone:bones[i]){
            V joint=vec(GET_PED_BONE_COORDS,e,bone,V{});
            float distance=(joint-contactPoint).len();
            if(distance<best){best=distance;limbIndex=i;}
        }
        if(limbIndex>=0&&!(s->limbs&(1u<<limbIndex))){
            s->pins[limbIndex]=vec(GET_PED_BONE_COORDS,e,bones[limbIndex][0],V{});
            s->limbs|=1u<<limbIndex;
        }
    }
    n(STOP_ENTITY_FIRE,e);
}
static void blackout(int e,int duration){
    auto s=state(e);if(!s)return;
    if(s->electric){s->emp=now+duration;return;}
    s->motor=n(_IS_VEHICLE_ENGINE_ON,e);s->siren=n(IS_VEHICLE_SIREN_ON,e);
    s->electric=true;s->emp=now+duration;
    n(SET_VEHICLE_ENGINE_ON,e,0,1,1);n(SET_VEHICLE_LIGHTS,e,1);
    n(SET_VEHICLE_SIREN,e,0);n(SET_VEHICLE_RADIO_ENABLED,e,0);
}
static void statusTick(bool reset){
    for(auto& s:effects){
        int e=s.e;if(!e)continue;
        if(!exists(e)||n(GET_ENTITY_MODEL,e)!=s.model){s={};continue;}
        if(s.frozen&&(reset||(!s.permanent&&due(s.thaw))||!alive(e))){
            n(FREEZE_ENTITY_POSITION,e,0);s.frozen=false;s.limbs=0;
        }
        if(s.frozen)for(int i=0;i<4;i++)if(s.limbs&(1u<<i)){
            n(SET_IK_TARGET,e,3+i,0,-1,s.pins[i],0,0,0);
            glow(s.pins[i],.105f,160,230,255,105);
        }
        if(s.electric&&(reset||due(s.emp))){
            n(SET_VEHICLE_LIGHTS,e,0);n(SET_VEHICLE_RADIO_ENABLED,e,1);
            n(SET_VEHICLE_ENGINE_ON,e,s.motor,1,0);if(s.siren)n(SET_VEHICLE_SIREN,e,1);
            s.electric=false;
        }
        if(s.ash&&(reset||due(s.ash))){
            n(SET_ENTITY_ALPHA,e,s.alpha,0);s.ash=0;
        }
        if(!s.ash&&!s.electric&&!s.frozen)s={};
    }
}
using Beam=Laser1Options;
static int props[3],breath;
static bool missingBeam;
static void removeProps(){for(int& e:props){if(exists(e))n(DELETE_OBJECT,&e);e=0;}}
static bool modelBeam(int slot,Str name,V at,V dir,float length){
    if(!*name)return false;
    int hash=n(GET_HASH_KEY,name);
    if(!n(IS_MODEL_IN_CDIMAGE,hash)){
        if(!missingBeam){
            char msg[256];sprintf(msg,"Beam model missing. Check %.120s. Using lines.",Lasers.BeamDlcName);
            notify(msg);missingBeam=true;
        }
        return false;
    }
    if(!n(HAS_MODEL_LOADED,hash)){n(REQUEST_MODEL,hash);return false;}
    int& obj=props[slot];
    if(!exists(obj)){
        obj=n(CREATE_OBJECT_NO_OFFSET,hash,at,0,0,0);
        if(!obj)return false;
        n(SET_ENTITY_COLLISION,obj,0,0);n(FREEZE_ENTITY_POSITION,obj,1);
        n(SET_MODEL_AS_NO_LONGER_NEEDED,hash);
    }
    n(SET_ENTITY_COORDS_NO_OFFSET,obj,at,0,0,0);
    n(SET_ENTITY_ROTATION,obj,float(atan2(double(dir.z),sqrt(double(dir.x*dir.x+dir.y*dir.y))))/rad,0.f,float(atan2(double(-dir.x),double(dir.y)))/rad,2,1);
    n(SET_ENTITY_VISIBLE,obj,length>0,0);return true;
}
static void drawBeam(int slot,V a,V b,const Beam& l){
    V d=b-a;float len=d.len();if(len<.01f)return;
    V axis=d.unit(),side=axis.cross(up).unit();if(side.len()<.1f)side=right;
    V normal=side.cross(axis).unit();
    bool model=modelBeam(slot,l.BeamModel,a,axis,len);
    int r=l.ColorR,g=l.ColorG,blue=l.ColorB;
    if(!model||len>l.BeamLength){
        line(a,b,255,250,242);
        int spokes=bound(l.Spokes,3,20),layers=bound(l.Layers,1,10);
        for(int j=0;j<spokes;j++){
            float angle=6.2831853f*j/spokes;
            V dir=side*cs(angle)+normal*sn(angle);
            V core=dir*l.CoreWidth;
            line(a+core,b+core,255,248,234);
            for(int i=1;i<=layers;i++){
                V u=dir*(l.Spread*i/layers);
                line(a+u,b+u,r,g,blue,220);
            }
        }
    }
    if(l.Glow){
        float step=limit(l.GlowStep,.05f,20);
        for(int i=1;i<=96&&i*step<len;i++)glow(a+axis*(i*step),l.GlowScale,r,g,blue,l.GlowAlpha);
    }
    glow(a,l.MuzzleGlowScale,255,255,255,175);
    glow(b,l.ImpactGlowScale,r,g,blue,180);
}
struct LaserClock {
    U shot,flash,damage,explosion,fire,impact,emp,knock;
    float remainder;
    int amount(int dps,float step){
        float total=remainder+limit(float(dps),0,1000000)*step;
        int whole=int(total);
        remainder=total-whole;
        return whole;
    }
    bool tick(int mode,int pulseMs,U time){
        if(mode!=1)return true;
        if(shot&&int(time-shot)<0)return false;
        shot=time+bound(pulseMs,50,60000);flash=time+90;return true;
    }
};
static LaserClock clockLaser;
static U heatSince,vehiclePartAt;
static int contact,partIndex;
static Hit pulse;
static void beamOff(){
    if(beamOn){post(beams[selected].PostFx,false);sound(2,"");stopSpec(Animations.HeatVision);removeProps();}
    contact=0;beamOn=false;clockLaser={};
}
static void vehicleHit(int e,V at,const Beam& l,float seconds){
    float damage=l.VehicleDamagePerSecond*l.VehicleDamageMult*seconds;
    if(l.VehicleDeform){
        V local=vec(GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS,e,at);
        n(SET_VEHICLE_DAMAGE,e,local,limit(damage,75,2400),.55f,1);
    }
    if(l.StructuralOnly&&every(vehiclePartAt,130)){
        int k=partIndex++%6;
        n(SMASH_VEHICLE_WINDOW,e,k);n(SET_VEHICLE_TYRE_BURST,e,k,1,900.f);
        if(partIndex>2)n(SET_VEHICLE_DOOR_BROKEN,e,k,0);
    }
    // No scripted vehicle explosions or negative engine health from continuous beams.
    // Avoid repairing a vehicle that was already destroyed by the world.
    float oldHp=f(GET_VEHICLE_ENGINE_HEALTH,e);
    if(oldHp>1&&damage>0){
        float hp=limit(oldHp-damage,1,oldHp);
        n(SET_VEHICLE_ENGINE_HEALTH,e,hp);
        if(hp<=1){n(SET_VEHICLE_ENGINE_ON,e,0,1,1);n(SET_VEHICLE_UNDRIVEABLE,e,1);}
    }
}
static void applyHit(Hit h,const Beam& l,float step){
    auto& t=clockLaser;
    int e=h.entity;V b=h.point;
    if(!h.hit){contact=0;t.remainder=0;return;}
    if(e!=contact){
        contact=e;heatSince=now;partIndex=0;vehiclePartAt=0;
        t.remainder=0;t.knock=0;
    }
    bool valid=e&&e!=ped&&exists(e),vehicle=valid&&car(e);
    bool cryo=l.Mode==2||eq(l.Effect,"freeze");
    bool cannon=selected==3&&l.Mode==1&&!cryo;
    if(every(t.impact,100)){
        if(cannon||cryo)fx(l.PtfxAsset,l.PtfxName,b,l.PtfxScale);
        shake(l.CameraShake*.25f);
    }
    if(cryo){if(valid)freeze(e,l.FreezePermanent,l.FreezeLimbs,b);return;}
    // One point of impact for both eyes. An old INI cannot re-enable projectiles.
    if(cannon){
        if(l.ExplosionType>=0&&every(t.explosion,l.ExplosionIntervalMs))
            explode(b,l.ExplosionType,1.f);
        return;
    }
    if(l.StartFires&&every(t.fire,l.FireIntervalMs))n(START_SCRIPT_FIRE,b,4,0);
    int damage=t.amount(l.PedDamagePerSecond,step);
    bool knock=l.Knockback>0&&every(t.knock,180);
    if(l.EmpRadius>0&&every(t.emp,250))
        nearby(b,l.EmpRadius,peds,cars,[&](int v,V){blackout(v,l.EmpDurationMs);});
    if(eq(l.Effect,"chain")){
        int leftCount=l.ChainTargets;
        nearby(b,l.ChainRange,0,peds,[&](int v,V d){
            if(v==e||leftCount<=0||!alive(v))return;
            --leftCount;V mid=b+d*.5f+up*.35f;
            line(b,mid,70,200,255);line(mid,b+d,200,255,255);
            if(damage)n(APPLY_DAMAGE_TO_PED,v,damage,0);
            if(knock)shove(v,d.unit()*float(l.Knockback));
        });
    }
    if(!valid)return;
    if(eq(l.Effect,"melt")){
        light(b,l.EmberScale,255,68,5,4);
        glow(b,l.EmberScale*.36f,255,90,10,110);
    }
    if(vehicle)vehicleHit(e,b,l,step);
    if(npc(e)){
        if(damage)n(APPLY_DAMAGE_TO_PED,e,damage,0);
        if(knock)shove(e,aim*float(l.Knockback)+up*2);
        if(eq(l.Effect,"incinerate"))n(START_ENTITY_FIRE,e);
        if(eq(l.Effect,"disintegrate")){
            n(APPLY_DAMAGE_TO_PED,e,200,0);shove(e,aim*15+up*6);
        }
        if(eq(l.Effect,"melt")){
            U heat=now-heatSince;

            if(l.IgniteAfterMs>0&&heat>=U(l.IgniteAfterMs)){
                glow(b+up*.04f,.07f,255,140,20,110);
                if(l.TargetFire&&!n(IS_ENTITY_ON_FIRE,e))n(START_ENTITY_FIRE,e);
            }
            if(l.Disintegrate&&heat>=U(l.MeltTimeMs)&&!n(IS_ENTITY_A_MISSION_ENTITY,e)){
                auto s=state(e);
                if(s&&!s->ash){
                    s->alpha=n(GET_ENTITY_ALPHA,e);s->ash=now+20000;
                    n(SET_ENTITY_HEALTH,e,0,0);n(STOP_ENTITY_FIRE,e);
                    n(SET_ENTITY_ALPHA,e,0,0);fx("core","ent_dst_wood_splinter",b,.4f);
                }
            }
        }
    }
}
static void lasers(bool held){
    int index=selected;
    int binds[]={Keys.Laser1,Keys.Laser2,Keys.Laser3,Keys.Laser4,Keys.Laser5};
    for(int i=0;i<5;i++)if(edge(binds[i]))index=i;
    if(PRESS(LaserCycle)&&(!pad||Controller.XRayVision!=Controller.LaserCycle||held))index=(selected+1)%5;
    if(index!=selected){beamOff();selected=index;notify(beams[index].Name);}
    if(!held){beamOff();return;}
    const auto& l=beams[selected];
    if(!beamOn){
        Str names[]={"heat_vision","plasma_arc","solar_flare_emp","pulse_cannon","cryo_beam"};
        beamOn=true;post(l.PostFx,true);sound(2,names[selected],true);
    }
    if(!air&&!breath)play(Animations.HeatVision,-1,49);
    auto& t=clockLaser;bool emit=t.tick(l.Mode,l.PulseMs,now);
    if(!emit&&due(t.flash)){for(int obj:props)if(obj)n(SET_ENTITY_VISIBLE,obj,0,0);return;}
    if(emit){
        Hit h=ray(cam,cam+aim*float(l.Range));
        V end=h.point;Hit obstruction=ray(eye,end+(end-eye).unit()*.03f);
        pulse=obstruction.hit?obstruction:h;
    }
    V centre=eye+forward*l.EyeForward,offset=right*(l.EyeSeparation*.5f);
    V a=centre-offset,b=centre+offset,target=pulse.point;
    float factor=l.Converge?0.f:1.f;
    if(l.Converge&&l.ConvergeDistance>0)factor=limit(1-(target-centre).len()/l.ConvergeDistance,0,1);
    drawBeam(0,a,target-offset*factor,l);drawBeam(1,b,target+offset*factor,l);
    if(pulse.hit){
        light(target,l.BeamRadius*3,l.ColorR,l.ColorG,l.ColorB,2);
        if(selected==3)modelBeam(2,l.BlastModel,target,aim,1);
        if(selected<3&&pulse.entity&&pulse.entity!=ped)
            glow(target+up*.025f,.055f,255,110,24,120);
    }else if(props[2])n(SET_ENTITY_VISIBLE,props[2],0,0);
    // Reset contact on even a single missed frame. Never transfer heat to a new target.
    if(!pulse.hit||pulse.entity!=contact){contact=0;t.remainder=0;}
    if(emit&&(l.Mode==1||due(t.damage))){
        float step=t.damage?limit((now-(t.damage-33))*.001f,.01f,.12f):.033f;
        t.damage=now+33;applyHit(pulse,l,step);
    }
}
#include "flight_motion.h"
static U spaceAt,takeoffAt,collideAt,knockAt;
static int parachuteAmmo;
static int pose;
static bool spaceHeld,flag362,flag363,hadChute;
static void flightEnd(bool land){
    if(!air)return;
    bool fromSuper=sonic;motion::reset();
    air=false;pose=0;sound(1,"");if(sonic)post(Flight.SupersonicPostFx,false);sonic=false;
    if(!exists(ped))return;
    n(SET_ENTITY_HAS_GRAVITY,ped,1);n(SET_PED_CAN_LEG_IK,ped,1);
    n(SET_PED_CONFIG_FLAG,ped,362,flag362);n(SET_PED_CONFIG_FLAG,ped,363,flag363);
    n(SET_PED_CAN_RAGDOLL,ped,General.NoRagdoll?0:int(wasRagdoll));
    if(hadChute)n(GIVE_WEAPON_TO_PED,ped,0xFBAB5776u,parachuteAmmo,0,0);
    if(land){
        speed(ped,V{});motion::landing(fallSpeed>=Landing.ShockwaveMinSpeed,fromSuper);
        if(fallSpeed>=Landing.ShockwaveMinSpeed){
            wave(pos,Landing.ShockRadius,Landing.ShockForce,Landing.ShockLift,Landing.ShockExplosionType,Landing.ShockCameraShake);
            sound(0,"landing_shockwave");
        }
    }
    velocity={};fallSpeed=0;
}
static void takeoff(){
    air=true;takeoffAt=now;pose=0;velocity=up*Flight.VerticalSpeed;
    flag362=n(GET_PED_CONFIG_FLAG,ped,362,1);flag363=n(GET_PED_CONFIG_FLAG,ped,363,1);
    hadChute=n(HAS_PED_GOT_WEAPON,ped,0xFBAB5776u,0);
    if(hadChute){parachuteAmmo=n(GET_AMMO_IN_PED_WEAPON,ped,0xFBAB5776u);n(REMOVE_WEAPON_FROM_PED,ped,0xFBAB5776u);}
    n(SET_PED_CONFIG_FLAG,ped,362,0);n(SET_PED_CONFIG_FLAG,ped,363,0);
    n(CLEAR_PED_TASKS_IMMEDIATELY,ped);n(SET_PED_CAN_RAGDOLL,ped,0);
    n(SET_ENTITY_HAS_GRAVITY,ped,0);n(SET_PED_CAN_LEG_IK,ped,0);
    motion::mode=motion::Mode::Hover;motion::once(motion::takeoff);sound(0,"takeoff");sound(1,"flight_loop",true);
}
static void flight(){
    bool held=HOLD(Fly),boost=HOLD(Supersonic);
    float x=pad?f(GET_DISABLED_CONTROL_NORMAL,0,30):float(down('D')-down('A'));
    float y=pad?-f(GET_DISABLED_CONTROL_NORMAL,0,31):float(down('W')-down('S'));
    float compensation=slow&&BulletTime.PlayerMovesNormally?BulletTime.PlayerRateBoost/limit(BulletTime.TimeScale,.05f,1):1;
    n(DISABLE_CONTROL_ACTION,0,22,1);
    if(!air){
        motion::playing();
        if(held&&!spaceHeld){spaceHeld=true;spaceAt=now;motion::reset();motion::once(motion::charge);}
        if(held&&spaceHeld&&now-spaceAt>=U(Keys.TapHoldMs)){spaceHeld=false;takeoff();}
        else if(!held&&spaceHeld){
            spaceHeld=false;
            if(cooldown(7,Cooldowns.SuperJumpMs)){
                motion::once(motion::launch);speed(ped,up*Jump.JumpPower+forward*(Jump.JumpForward*y));
                sound(0,"super_jump");
            }
        }
        if(!air){
            n(SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER,player,boost?limit(SuperSpeed.SprintMultiplier,1,1.49f):1.f);
            if(boost&&y>.1f&&!n(IS_ENTITY_IN_AIR,ped)){
                V dir=forward;dir.z=0;speed(ped,dir.unit()*(SuperSpeed.SpeedBoost*compensation)+up*vec(GET_ENTITY_VELOCITY,ped).z);
            }
            return;
        }
    }
    n(DISABLE_CONTROL_ACTION,0,144,1);n(DISABLE_CONTROL_ACTION,0,145,1);n(DISABLE_CONTROL_ACTION,0,44,1);
    n(SET_PED_RESET_FLAG,ped,217,1);
    if(n(IS_PED_IN_PARACHUTE_FREE_FALL,ped)||n(GET_PED_PARACHUTE_STATE,ped)>=0){
        n(CLEAR_PED_TASKS_IMMEDIATELY,ped);n(SET_ENTITY_HAS_GRAVITY,ped,0);pose=0;
    }
    bool descend=HOLD(Descend),start=now-takeoffAt<330;
    float height=f(GET_ENTITY_HEIGHT_ABOVE_GROUND,ped);
    if(!start&&(descend||down(Keys.Land)||velocity.z<-4)&&height<=1.55f+limit(-velocity.z*dt,0,3)){
        flightEnd(true);return;
    }
    auto stage=motion::choose(y,boost);
    bool top=stage==motion::Mode::Super;
    if(top!=sonic){
        sonic=top;post(Flight.SupersonicPostFx,sonic);
        if(sonic&&Flight.SonicBoom){sound(0,"sonic_boom");if(Flight.SonicCameraShake)shake(.65f);}
    }
    V command=forward*y+right*x;
    bool moving=command.len()>.12f;
    if(boost&&y<=.2f){command=forward+right*x;moving=true;}
    V goal=moving?command.unit()*(sonic?Flight.SupersonicSpeed:boost?Flight.BoostSpeed:Flight.CruiseSpeed):V{};
    goal.z+=(int(held||start)-int(descend))*Flight.VerticalSpeed;
    float blend=limit(dt*60*(goal.len()>.01f?Flight.Acceleration:Flight.HoverDrag),0,1);
    velocity=velocity+(goal-velocity)*blend;fallSpeed=limit(-velocity.z,0,1000);
    pose=stage==motion::Mode::Hover?1:stage==motion::Mode::Cruise?2:sonic?4:3;
    float vertical=held?1.f:descend?-1.f:pose==1?0.f:command.unit().z;
    motion::update(stage,x,y,vertical);
    n(SET_ENTITY_ROTATION,ped,moving?rot.x*Flight.PitchScale:0.f,-x*Flight.BankAngle,rot.z,2,1);
    speed(ped,velocity*compensation);
    if(Flight.KnockPedsInFlight&&velocity.len()>=Flight.FlightKnockMinSpeed&&every(knockAt,85))
        nearby(pos,Flight.FlightKnockRadius,0,peds,[&](int e,V d){shove(e,d.unit()*15+velocity*.55f+up*6);});
    if(sonic&&Flight.FlyThroughDamage&&n(HAS_ENTITY_COLLIDED_WITH_ANYTHING,ped)&&every(collideAt,220))
        explode(pos+velocity.unit()*2,5,.65f);
}
static void view(){
    cam=vec(GET_GAMEPLAY_CAM_COORD);rot=vec(GET_GAMEPLAY_CAM_ROT,2);
    right={cs(rot.z*rad),sn(rot.z*rad),0};
    forward={-right.y*cs(rot.x*rad),right.x*cs(rot.x*rad),sn(rot.x*rad)};
    eye=vec(GET_PED_BONE_COORDS,ped,31086,V{0,.035f,.055f});
    if(Reticle.FollowMouse){
        n(DISABLE_CONTROL_ACTION,0,1,1);n(DISABLE_CONTROL_ACTION,0,2,1);
        rx=limit(rx+Reticle.MouseSpeed*f(GET_DISABLED_CONTROL_NORMAL,0,1)*.025f,.02f,.98f);
        ry=limit(ry+Reticle.MouseSpeed*f(GET_DISABLED_CONTROL_NORMAL,0,2)*.025f,.02f,.98f);
        if(edge(Reticle.RecenterKey)){rx=ry=.5f;}
    }
    float field=camera?zoom:f(GET_GAMEPLAY_CAM_FOV);
    float slope=sn(field*rad*.5f)/limit(cs(field*rad*.5f),.01f,1);
    aim=Reticle.AimPowersAtReticle?(forward+(right*((rx-.5f)*1.7778f)+right.cross(forward)*(.5f-ry))*(2*slope)).unit():forward;
}
static void drawHud(){
    if(Reticle.Enabled&&(combat||Reticle.AlwaysOn)){
        float s=limit(Reticle.Size,.001f,.05f);
        int r=locked?255:Reticle.ColorR,g=locked?65:Reticle.ColorG,b=locked?45:Reticle.ColorB;
        if(eq(Reticle.Style,"cross")){
            rect(rx,ry,s*1.25f,.0016f,r,g,b);rect(rx,ry,.001f,s*2,r,g,b);
        }else{
            bool diamond=eq(Reticle.Style,"diamond");
            for(int i=0;i<10;i++){
                float d=s*i*.11f;
                for(int sign=-1;sign<=1;sign+=2){
                    float x=rx+sign*d*.55f;
                    rect(x,ry+d,.0012f,.002f,r,g,b);
                    if(diamond)rect(x,ry-d,.0012f,.002f,r,g,b);
                }
            }
            if(!diamond)rect(rx,ry+s,.0011f,s*1.9f,r,g,b);
        }
    }
    if(General.ShowHud){
        char msg[320];sprintf(msg,"BlackWhite  |  %s  |  %s",air?(sonic?"SUPERBOOST":pose==3?"BOOST":pose==1?"HOVER":"FLIGHT"):"GROUND",beams[selected].Name);
        text(General.HudX,General.HudY,msg);
        if(Cooldowns.ShowHud){
            Str names[]={"Clap","Pound","Piledrive","Flare","Takedown","Uppercut","Bullet Time","Jump","Breath"};
            for(int i=0;i<9;i++){
                U t=i==8?breathUntil:cd[i];if(due(t))continue;
                sprintf(msg,"%s  %us",names[i],(t-now+999)/1000);text(General.HudX,General.HudY+.032f,msg);break;
            }
        }
    }
}
static void telescopeOff(){
    if(camera){n(RENDER_SCRIPT_CAMS,0,1,180,1,0);n(DESTROY_CAM,camera,0);camera=0;}
}
static void senses(){
    if(PRESS(XRayVision)&&!(pad&&Controller.XRayVision==Controller.LaserCycle&&HOLD(HeatVision))){xray=!xray;post(XRay.PostFx,xray);}
    if(PRESS(SuperHearing))hearing=!hearing;
    if(HOLD(Telescope)){
        if(!camera){camera=n(CREATE_CAM,"DEFAULT_SCRIPTED_CAMERA",1);zoom=Telescope.StartFov;if(camera)n(RENDER_SCRIPT_CAMS,1,1,180,1,0);}
        if(camera){
            zoom=limit(zoom-Telescope.ZoomSpeed*dt,Telescope.MinFov,Telescope.StartFov);
            n(SET_CAM_COORD,camera,cam);n(SET_CAM_ROT,camera,rot,2);n(SET_CAM_FOV,camera,zoom);
        }
    }else telescopeOff();
    if(hearing)n(_SET_RADAR_ZOOM_LEVEL_THIS_FRAME,float(SuperHearing.RadarZoom));
    if(hearing||xray||locked){
        float range=hearing?SuperHearing.Radius:xray?XRay.Range:Combat.LockRange;
        nearby(pos,range,0,peds,[&](int e,V d){
            if(!alive(e))return;
            bool target=e==locked&&Combat.ShowTargetMarker;
            if(!target&&!(xray&&XRay.Markers&&d.len()<=XRay.Range)&&!(hearing&&(SuperHearing.HighlightThroughWalls||n(HAS_ENTITY_CLEAR_LOS_TO_ENTITY,ped,e,17))))return;
            float x,y;if(n(_WORLD3D_TO_SCREEN2D,pos+d+up*.7f,&x,&y)){
                int r=target?255:75,g=target?55:215;
                for(int sign=-1;sign<=1;sign+=2){
                    rect(x+sign*.007f,y,.001f,.026f,r,g,255);rect(x,y+sign*.013f,.014f,.0014f,r,g,255);
                }
            }
        });
    }
}
struct Round{V at,v;U end;bool ice;};
static Round rounds[96];static unsigned nextRound;
static U shotScan,snipeAt,deflectAt;
static void spark(V p){
    if(Deflection.BulletSparks)fx(Deflection.SparkAsset,Deflection.SparkName,p,Deflection.SparkScale);
    if(every(deflectAt,100))sound(0,"bullet_deflect");
}
static void slowOff(){
    if(!slow)return;
    n(SET_TIME_SCALE,1.f);post(BulletTime.PostFx,false);slow=false;
    for(auto& q:rounds){if(q.end&&q.ice)spark(q.at);q={};}
    cooldown(6,Cooldowns.BulletTimeMs);
}
static void bullets(){
    if(PRESS(BulletTime)){
        if(slow)slowOff();
        else if(due(cd[6])){slow=true;post(BulletTime.PostFx,true);sound(0,"bullet_time");}
    }
    if(!slow){
        if(Deflection.BulletSparks&&n(HAS_ENTITY_BEEN_DAMAGED_BY_WEAPON,ped,0,2)){
            spark(pos+up*.4f);n(CLEAR_ENTITY_LAST_WEAPON_DAMAGE,ped);
        }
        return;
    }
    const auto& b=BulletTime;
    n(SET_TIME_SCALE,limit(b.TimeScale,.05f,1));
    if(b.PlayerMovesNormally)n(SET_PED_MOVE_RATE_OVERRIDE,ped,limit(b.PlayerRateBoost/limit(b.TimeScale,.05f,1),1,10));
    if(every(shotScan,35))nearby(pos,b.TrackRadius,0,peds,[&](int e,V){
        if(!n(IS_PED_SHOOTING,e))return;
        V a=vec(GET_PED_BONE_COORDS,e,57005,V{.15f,0,0});NV dest{};
        V direction=n(GET_PED_LAST_WEAPON_IMPACT_COORD,e,&dest)?(dest.vec()-a).unit():(pos-a).unit();
        rounds[nextRound++%96]={a,direction*b.BulletSpeed,now+6000,false};
    });
    for(auto& q:rounds){
        if(!q.end||due(q.end)){q.end=0;continue;}
        V delta=q.at-pos;
        if(HOLD(FreezeBreath))q.ice=true;
        if(HOLD(SuperBreath)){q.ice=false;q.v=delta.unit()*b.BlowAwaySpeed;}
        if(HOLD(HeatVision)&&delta.len()<=b.LaserSnipeRange&&every(snipeAt,1000/bound(b.LaserSnipePerSecond,1,100))){
            line(eye,q.at,255,42,18);spark(q.at);q.end=0;continue;
        }
        V step=q.ice?V{}:q.v*dt;
        float projection=limit(-delta.dot(step)/limit(step.dot(step),.0001f,99999),0,1);
        if(b.DeflectOnContact&&(delta+step*projection).len()<=b.DeflectRadius){spark(q.at);q.end=0;continue;}
        q.at=q.at+step;
        if(b.ShowBullets){
            glow(q.at,b.BulletSize,q.ice?120:b.TrailR,b.TrailG,q.ice?255:b.TrailB,220);
            if(!q.ice)line(q.at,q.at-q.v.unit()*b.TrailLength,b.TrailR,b.TrailG,b.TrailB,145);
        }
    }
}
static U puff,windAt;
static void breathEnd(){
    if(breath){stopSpec(breath==3?Animations.Tornado:Animations.Breath);sound(3,"");}
    breath=0;breathStart=0;
}
static void wind(){
    int mode=HOLD(TornadoSpin)?3:slow?0:HOLD(FreezeBreath)?1:HOLD(SuperBreath)?2:0;
    if(!mode||!due(breathUntil)){breathEnd();return;}
    if(!breath)breathStart=now;
    if(Overheat.Enabled&&Overheat.BreathMaxMs>0&&now-breathStart>=U(Overheat.BreathMaxMs)){
        breathUntil=now+Overheat.BreathCooldownMs;breathEnd();return;
    }
    if(mode!=breath){
        if(breath)stopSpec(breath==3?Animations.Tornado:Animations.Breath);
        breath=mode;sound(3,mode==3?"tornado_spin":mode==1?"freeze_breath":"super_breath",true);
    }
    if(!air)play(mode==3?Animations.Tornado:Animations.Breath,-1,mode==3?1:49);
    if(mode==3){
        n(SET_ENTITY_HEADING,ped,float(now%36000)*Tornado.SpinRate*.05729578f);
        if(every(windAt,65))nearby(pos,Tornado.Radius,0,cars,[&](int e,V d){
            V dir=d.unit();shove(e,up.cross(dir)*Tornado.Force-dir*8+up*Tornado.Lift);
        });
        return;
    }
    bool ice=mode==1;const auto& b=FreezeBreath;
    float range=ice?b.Range:SuperBreath.Range;
    float angle=(ice?b.ConeAngle:SuperBreath.ConeAngle)*.5f*rad;
    V mouth=eye-up*.08f;
    if(ice&&b.DrawCone){
        int steps=bound(b.ConeDensity,1,42);
        for(int i=0;i<steps;i++){
            float phase=i*6.283185f/steps;
            V d=aim*cs(angle)+(right*cs(phase)+right.cross(aim)*sn(phase))*sn(angle);
            line(mouth,mouth+d*range,b.ColorR,b.ColorG,b.ColorB,b.ConeAlpha);
        }
    }
    if(ice&&every(puff,b.SmokeIntervalMs)){
        int count=bound(b.SmokePuffs,1,12);
        for(int i=1;i<=count;i++){
            V pt=mouth+aim*(range*i/count);
            fx(b.PtfxAsset,b.PtfxName,pt,b.PuffScale,b.TintR,b.TintG,b.TintB);
            if(b.ExtinguishFires)n(STOP_FIRE_IN_RANGE,pt,range/count+1);
        }
    }
    if(every(windAt,65))nearby(mouth,range,0,cars,[&](int e,V d){
        if(d.unit().dot(aim)<cs(angle)||!n(HAS_ENTITY_CLEAR_LOS_TO_ENTITY,ped,e,17))return;
        if(ice)freeze(e,false,false);
        else shove(e,aim*(car(e)?SuperBreath.VehicleForce:SuperBreath.PedForce)+up*4);
    });
}
static int pending,liftTarget;static U impactAt;
static void release(bool launch){
    if(exists(carried)){
        n(DETACH_ENTITY,carried,1,1);
        if(launch)speed(carried,aim*Strength.ThrowSpeed);
    }
    carried=0;stopSpec(Animations.CarryIdle);stopSpec(Animations.CarryWalk);stopSpec(Animations.CarryRun);
    stop(Strength.CarryDict,Strength.CarryAnim);
}
static void schedule(int what,Str anim){
    pending=what;impactAt=now+bound(parse(anim).impact,0,5000);play(anim,950,48);
}
static void powers(){
    if(carried&&!exists(carried))carried=0;
    if(!pending){
        if(PRESS(ThunderClap)&&cooldown(0,Cooldowns.ThunderClapMs))schedule(1,Animations.ThunderClap);
        else if(PRESS(GroundPound)&&cooldown(1,Cooldowns.GroundPoundMs))schedule(2,Animations.GroundPound);
        else if(PRESS(LiftThrow)){
            if(carried)schedule(4,Animations.Throw);
            else{
                float best=Strength.LiftRange+1;liftTarget=0;
                nearby(pos,Strength.LiftRange,peds,count,[&](int e,V d){
                    float score=d.len()-d.unit().dot(aim)*3;
                    if(score<best&&!n(IS_ENTITY_A_MISSION_ENTITY,e)){best=score;liftTarget=e;}
                });
                if(liftTarget)schedule(3,Animations.Lift);
            }
        }
    }
    if(carried&&!pending){
        float v=f(GET_ENTITY_SPEED,ped);Str clip=v>3?Animations.CarryRun:v>.4f?Animations.CarryWalk:Animations.CarryIdle;
        Clip a=parse(clip);if(!animate(ped,a.dict,a.name,49))animate(ped,Strength.CarryDict,Strength.CarryAnim,49);
    }
    if(pending&&due(impactAt)){
        if(pending==1){wave(pos,ThunderClap.Radius,ThunderClap.Force,ThunderClap.Lift);sound(0,"thunder_clap");}
        if(pending==2){
            float mult=1+limit(fallSpeed/40,0,2);
            wave(pos,Landing.ShockRadius*mult,Landing.ShockForce*mult,Landing.ShockLift*mult,Landing.ShockExplosionType,Landing.ShockCameraShake);
            sound(0,"ground_pound");
        }
        if(pending==3&&exists(liftTarget)&&(position(liftTarget)-pos).len()<Strength.LiftRange+2){
            carried=liftTarget;n(ATTACH_ENTITY_TO_ENTITY,carried,ped,0,Strength.CarryOffsetX,Strength.CarryOffsetY,Strength.CarryOffsetZ,V{},0,0,0,0,2,1);
        }
        if(pending==4)release(true);
        pending=0;
    }
    if(PRESS(SolarFlare)&&cooldown(3,Cooldowns.SolarFlareMs)){
        auto& s=SolarFlare;
        sound(0,"solar_flare_emp");shake(s.CameraShake);explode(pos,s.ExplosionType,0.f);
        nearby(pos,s.Radius,0,cars,[&](int e,V d){
            if(car(e)){
                blackout(e,s.EmpDurationMs);
                if(s.DestroyVehicles){n(SET_VEHICLE_ENGINE_HEALTH,e,1000.f-s.VehicleDamage);n(EXPLODE_VEHICLE,e,1,0);}
            }else{
                shove(e,d.unit()*s.PedForce);if(s.KillPeds)n(APPLY_DAMAGE_TO_PED,e,s.PedDamage,0);
            }
            if(s.Ignite)n(START_ENTITY_FIRE,e);
        });
    }
}
static int pick(float range,bool precise){
    float best=100000;int result=0;
    nearby(pos,range,0,peds,[&](int e,V d){
        if(!alive(e)||(Combat.LockOnlyHostile&&!n(IS_PED_IN_COMBAT,e,ped)))return;
        float facing=d.unit().dot(aim);
        if(facing<cs(Combat.LockCone*.5f*rad))return;
        float score=d.len()+range*(1-facing);
        if(precise){
            float x,y;if(!n(_WORLD3D_TO_SCREEN2D,pos+d,&x,&y))return;
            score=(x-rx)*(x-rx)+(y-ry)*(y-ry);if(score>Reticle.LockRadius*Reticle.LockRadius)return;
        }
        if(score<best){result=e;best=score;}
    });return result;
}
struct Strike{int type,target,stage;U started,deadline;Clip clip;};
static Strike attack;
static U comboEnd,punchAt;static int combo;
static void cancelAttack(){
    if(attack.stage>=3&&exists(attack.target))n(DETACH_ENTITY,attack.target,1,1);
    attack={};
}
static void melee(){
    if(PRESS(CombatMode)){combat=!combat;locked=0;cancelAttack();notify(combat?"Combat ON":"Combat OFF");}
    if(!combat)return;
    auto& c=Combat;
    if(!alive(locked)||(position(locked)-pos).len()>c.LockRange*1.6f)locked=0;
    if(c.LockOn&&PRESS(LockTarget))locked=locked?0:pick(c.LockRange,true);
    bool punch=down(1,24);
    if(punch)n(DISABLE_CONTROL_ACTION,0,24,1);
    auto& a=attack;
    if(!a.type){
        int type=PRESS(Piledrive)?4:PRESS(Takedown)&&(!air||!pad)?3:PRESS(UppercutLaunch)?2:punch&&due(punchAt)?1:0;
        if(!type)return;
        int e=locked?locked:pick(c.LockOn?c.LockRange:c.ApproachRange,false);
        if(!e&&type==1){
            nearby(pos,3.8f,peds,cars,[&](int v,V d){if(!e&&d.unit().dot(aim)>.35f)e=v;});
            if(e){shove(e,aim*Strength.VehiclePunchForce+up*Strength.PunchLift);sound(0,"super_punch");punchAt=now+c.HitMoveMs;}
            return;
        }
        if(!e||(type==4&&!cooldown(2,Cooldowns.PiledriveMs))||(type==3&&!cooldown(4,Cooldowns.TakedownMs))||(type==2&&!cooldown(5,Cooldowns.UppercutMs)))return;
        if(c.LockOn)locked=e;
        a.type=type;a.target=e;a.started=now;
        bool rear=vec(GET_ENTITY_FORWARD_VECTOR,e).dot(position(e)-pos)>0;
        a.clip=parse(type==1?c.HitMoves:type==2?c.UppercutPair:rear?c.TakedownsRear:c.TakedownsFront,now%1024);
    }
    int e=a.target;
    if(!exists(e)||(!a.stage&&(!alive(e)||now-a.started>U(c.ApproachTimeoutMs)))){cancelAttack();return;}
    V delta=position(e)-pos;
    if(!a.stage){
        float stopAt=a.type==1?c.LungeStopDist:a.type==4?Piledrive.GrabRange:limit(c.ApproachStopDist,.5f,c.TakedownRange);
        if(delta.len()>stopAt){
            speed(ped,delta.unit()*limit((delta.len()-stopAt+.1f)/dt,1,a.type==1?c.LungeSpeed:c.ApproachSpeed));return;
        }
        if(a.type==4){
            if(air)flightEnd(false);
            n(ATTACH_ENTITY_TO_ENTITY,e,ped,0,0.f,.85f,.2f,V{},0,0,0,1,2,1);
            a.stage=3;a.deadline=now+Piledrive.LiftMs;return;
        }
        if(!ready(a.clip.dict)&&now-a.started<900)return;
        float heading=float(atan2(double(-delta.x),double(delta.y)))/rad;
        n(SET_ENTITY_HEADING,ped,heading);
        if(a.type==3&&c.TakedownZOffset!=0)n(SET_ENTITY_COORDS_NO_OFFSET,e,position(e)+up*c.TakedownZOffset,0,0,0);
        if(a.type!=1||c.PairedHits){
            bool rear=a.type==3&&vec(GET_ENTITY_FORWARD_VECTOR,e).dot(delta)>0;
            n(SET_ENTITY_HEADING,e,rear?heading:heading+180.f);
            animate(ped,a.clip.dict,a.clip.name,8,c.HitMoveMs);animate(e,a.clip.dict,a.clip.other,8,c.HitMoveMs);
        }
        a.stage=1;a.deadline=now+c.HitImpactMs;punchAt=now+c.HitMoveMs;
    }
    if(a.stage==1&&due(a.deadline)){
        if(due(comboEnd))combo=0;
        float scale=limit(1+combo*c.ComboForceStep,1,c.ComboForceMax);combo++;comboEnd=now+c.ComboWindowMs;
        int damage=a.type==2?c.UppercutDamage:a.type==3?c.TakedownDamage:c.HitDamage;
        n(APPLY_DAMAGE_TO_PED,e,damage,0);
        if(a.type!=3||c.TakedownLaunch)shove(e,delta.unit()*((a.type==3?c.TakedownLaunchForce:Strength.PunchForce)*scale)+up*(a.type==2?c.UppercutForce:Strength.PunchLift));
        sound(0,"super_punch");a={};
    }else if(a.stage==3){
        speed(ped,up*Piledrive.LiftSpeed);if(due(a.deadline)){a.stage=4;a.deadline=now+4000;}
    }else if(a.stage==4){
        speed(ped,up*(-Piledrive.SlamSpeed));
        if(f(GET_ENTITY_HEIGHT_ABOVE_GROUND,ped)<1.9f||due(a.deadline)){
            cancelAttack();speed(ped,V{});wave(pos,Piledrive.ImpactRadius,Piledrive.ImpactForce,18);
            n(APPLY_DAMAGE_TO_PED,e,Piledrive.Damage,0);sound(0,"piledrive_slam");
        }
    }
}
static void deactivate(){
    motion::reset();
    beamOff();breathEnd();slowOff();telescopeOff();statusTick(true);cancelAttack();
    if(xray)post(XRay.PostFx,false);
    if(exists(ped)){
        if(carried)release(false);
        flightEnd(false);n(SET_PED_CAN_RAGDOLL,ped,int(wasRagdoll));
    }
    if(General.Invincible)n(SET_PLAYER_INVINCIBLE,player,int(wasInvincible));
    n(SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER,player,1.f);
    for(int i=0;i<4;i++)sound(i,"");
    memset(cd,0,sizeof(cd));scanAt=breathUntil=punchAt=0;
    rx=ry=.5f;spaceHeld=enabled=xray=hearing=false;pending=locked=carried=ped=0;
}
static void activate(int id){
    settings();ped=id;player=n(PLAYER_ID);enabled=true;combat=true;
    wasInvincible=n(GET_PLAYER_INVINCIBLE,player);wasRagdoll=n(CAN_PED_RAGDOLL,ped);
    selected=bound(Lasers.Default-1,0,4);
    ready(Flight.HoverDict);ready(Flight.FlyDict);ready(Flight.SupersonicDict);
    notify("BlackWhite ~g~ON");
}
static void tick(bool& autoStart){
    DWORD process=0;GetWindowThreadProcessId(GetForegroundWindow(),&process);
    bool focus=process==GetCurrentProcessId()&&!n(IS_PAUSE_MENU_ACTIVE);
    memcpy(prev,keys,sizeof(keys));
    for(int i=1;i<255;i++)keys[i]=focus&&(GetAsyncKeyState(i)&0x8000);
    int id=n(PLAYER_PED_ID);
    if(!alive(id)||n(IS_CUTSCENE_ACTIVE)||n(IS_PLAYER_SWITCH_IN_PROGRESS)){
        if(enabled)deactivate();
        return;
    }
    if(enabled&&ped!=id)deactivate();
    if(focus&&(edge(Keys.Toggle)||autoStart)){
        autoStart=false;
        if(enabled){deactivate();notify("BlackWhite ~r~OFF");return;}
        activate(id);
    }
    if(!enabled)return;
    if(General.Invincible)n(SET_PLAYER_INVINCIBLE,player,1);
    if(General.NoRagdoll)n(SET_PED_CAN_RAGDOLL,ped,0);
    if(General.NoWantedLevel)n(CLEAR_PLAYER_WANTED_LEVEL,player);
    if(General.InfiniteStamina)n(RESTORE_PLAYER_STAMINA,player,1.f);
    statusTick(false);
    if(!focus||n(IS_PED_IN_ANY_VEHICLE,ped,1)){
        beamOff();breathEnd();slowOff();telescopeOff();cancelAttack();
        if(carried)release(false);
        if(air)flightEnd(false);
        motion::reset();spaceHeld=false;return;
    }
    pos=position(ped);pad=!n(KEYBOARD_MODE,0);scan();view();
    int blocked[]={21,23,26,37,44,45,140,141,142};
    for(int id:blocked)n(DISABLE_CONTROL_ACTION,0,id,1);
    if(HOLD(HeatVision))n(DISABLE_CONTROL_ACTION,0,24,1);
    if(attack.stage<3)flight();
    senses();bullets();melee();powers();wind();
    lasers(HOLD(HeatVision));drawHud();
}
static void script(){
    if(enabled)deactivate();
    DWORD len=GetModuleFileNameA(module,base,470);
    if(!len||len>=470)return;
    char* slash=strrchr(base,'\\');if(!slash)return;slash[1]=0;
    sprintf(path,"%.469sSuperman.ini",base);settings();
    bool start=General.StartEnabled;
    U last=GetTickCount();for(;;){
        now=GetTickCount();dt=limit((now-last)*.001f,.001f,.1f);last=now;
        tick(start);scriptWait(0);
    }
}
}
extern "C" BOOL APIENTRY DllMain(HMODULE m,DWORD reason,LPVOID){
    if(reason==1){bw::module=m;scriptRegister(m,bw::script);}
    if(reason==0)scriptUnregister(m);
    return 1;
}
