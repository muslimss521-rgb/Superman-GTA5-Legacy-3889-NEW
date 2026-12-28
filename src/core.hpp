#pragma once
namespace BW {
Time now;
float dt;
struct Timer {
    Time end;
    bool running;
    bool busy()const{return running&&int(end-now)>0;}
    void set(int ms){end=now+Time(ms>0?ms:0);running=true;}
    bool every(int ms){if(busy())return false;set(ms);return true;}
};
struct Heat {
    Time start;
    Timer rest;
    bool held;
    bool allow(bool down,int maxMs,int cooldown){
        if(!down||rest.busy()){held=false;return false;}
        if(!held){held=true;start=now;}
        if(cfg.Overheat.Enabled&&maxMs>0&&now-start>=Time(maxMs)){
            held=false;rest.set(cooldown);return false;
        }
        return true;
    }
};
struct Input {
    bool down[Actions],tap[Actions],released[Actions],mouse,attack;
    float x,y;
    bool key(int k){return k>0&&k<256&&(GetAsyncKeyState(k)&0x8000);}
    void poll(bool focused,bool enabled,bool airborne){
        bool pad=focused&&enabled&&!call(KEYBOARD,0);
        for(int i=0;i<Actions;i++){
            bool active=focused&&key(keys[i]);
            if(pad&&pads[i]>=0){
                call(DISABLE_CONTROL_ACTION,0,pads[i],1);
                bool pressed=call(IS_DISABLED_CONTROL_PRESSED,0,pads[i]);
                if(pads[LaserCycle]==pads[XRayVision]&&
                   ((i==LaserCycle&&!down[HeatVision])||(i==XRayVision&&down[HeatVision])))pressed=false;
                if(i==Takedown&&airborne&&pads[i]==pads[Descend])pressed=false;
                active|=pressed;
            }
            released[i]=down[i]&&!active;tap[i]=active&&!down[i];down[i]=active;
        }
        bool left=focused&&(key(1)||(pad&&call(IS_DISABLED_CONTROL_PRESSED,0,24)));
        attack=left&&!mouse;mouse=left;
        Word axis=airborne?GET_DISABLED_CONTROL_NORMAL:GET_CONTROL_NORMAL;
        x=focused?(pad?real(axis,0,30):float(key('D')-key('A'))):0;
        y=focused?(pad?-real(axis,0,31):float(key('W')-key('S'))):0;
        if(pad&&airborne){
            if(fabs(x)<.14f)x=0;
            if(fabs(y)<.14f)y=0;
        }
    }
} input;
struct Frame {
    int hero,player;
    V pos,cam,eye,dir,right,vertical,rotation;
    float height,rx,ry;
    void update(){
        pos=vector(GET_ENTITY_COORDS,hero,0);
        cam=vector(GET_GAMEPLAY_CAM_COORD);
        rotation=vector(GET_GAMEPLAY_CAM_ROT,2);
        float pitch=rotation.x*rad,yaw=rotation.z*rad;
        right={cosine(yaw),sine(yaw),0};
        dir={-sine(yaw)*cosine(pitch),cosine(yaw)*cosine(pitch),sine(pitch)};
        vertical={sine(yaw)*sine(pitch),-cosine(yaw)*sine(pitch),cosine(pitch)};
        eye=vector(GET_PED_BONE_COORDS,hero,31086,0.f,0.f,.04f);
        height=real(GET_ENTITY_HEIGHT_ABOVE_GROUND,hero);
        auto& r=cfg.Reticle;
        if(!r.FollowMouse||input.key(r.RecenterKey)){rx=ry=.5f;}
        else{
            rx=clamp(rx+real(GET_DISABLED_CONTROL_NORMAL,0,1)*r.MouseSpeed,.02f,.98f);
            ry=clamp(ry+real(GET_DISABLED_CONTROL_NORMAL,0,2)*r.MouseSpeed,.02f,.98f);
            call(DISABLE_CONTROL_ACTION,0,1,1);call(DISABLE_CONTROL_ACTION,0,2,1);
        }
        if(r.AimPowersAtReticle){
            float fov=real(GET_GAMEPLAY_CAM_FOV)*rad*.5f;
            float scale=2*sine(fov)/clamp(cosine(fov),.05f,1);
            dir=(dir+right*((rx-.5f)*scale*real(GET_ASPECT_RATIO,0))+vertical*((.5f-ry)*scale)).normal();
        }
    }
} frame;
bool exists(int e){return e&&call(DOES_ENTITY_EXIST,e);}
bool living(int e){return exists(e)&&!call(IS_ENTITY_DEAD,e,0);}
bool person(int e){return e&&call(IS_ENTITY_A_PED,e);}
bool vehicle(int e){return e&&call(IS_ENTITY_A_VEHICLE,e);}
V where(int e){return vector(GET_ENTITY_COORDS,e,0);}
void move(int e,V v){call(SET_ENTITY_VELOCITY,e,v);}
void shove(int e,V v){
    if(person(e))call(SET_PED_TO_RAGDOLL,e,600,900,0,0,0,0);
    move(e,v);
}
struct Contact {V point;int object;bool hit;};
Contact trace(V from,V to){
    int ticket=call(PROBE,from,to,511,frame.hero,7),hit=0,object=0;
    Slots p{},normal{};
    int done=call(_GET_RAYCAST_RESULT,ticket,&hit,&p,&normal,&object);
    if(done==2&&hit)return {p.xyz(),object,true};
    return {to,0,false};
}
struct List {
    int id[512],size;
    bool loaded;Timer refresh;
};
List pool[3];
#ifdef BW_TEST
int enumerate(int,int*,int);
#else
int enumerate(int type,int* out,int n){return (type==0?api.peds:type==1?api.cars:api.objects)(out,n);}
#endif
template<class Fn> void around(V center,float radius,int mask,Fn fn){
    for(int type=0;type<3;++type)if(mask&(1<<type)){
        auto& l=pool[type];
        if(!l.loaded||!l.refresh.busy()){
            l.refresh.set(65);l.size=enumerate(type,l.id,512);l.loaded=true;
        }
        for(int i=0;i<l.size&&i<512;++i){
            int id=l.id[i];
            if(id==frame.hero||!exists(id))continue;
            V d=where(id)-center;
            if(d.dot(d)<=radius*radius)fn(id,d,type);
        }
    }
}
void post(Text name,bool on){
    if(!*name)return;
    if(on)call(FX_START,name,0,1);else call(FX_STOP,name);
}
void shake(float power){if(power>0)call(SHAKE_GAMEPLAY_CAM,"SMALL_EXPLOSION_SHAKE",power);}
void spark(Text asset,Text name,V point,float size){
    if(!*asset||!*name)return;
    if(!call(HAS_NAMED_PTFX_ASSET_LOADED,asset)){call(REQUEST_NAMED_PTFX_ASSET,asset);return;}
    call(SELECT_PARTICLE,asset);
    call(START_PARTICLE_FX_NON_LOOPED_AT_COORD,name,point,0.f,0.f,0.f,size,0,0,0);
}
char command[1600];
void audio(int channel,Text file=nullptr,float level=1){
    if(!cfg.Sound.Enabled)return;
    sprintf(command,"close bw%d",channel);mciSendStringA(command,nullptr,0,nullptr);
    if(!file||strchr(cfg.Sound.Folder,'"'))return;
    sprintf(command,"open \"%s%s\\%s.wav\" type waveaudio alias bw%d",directory,cfg.Sound.Folder,file,channel);
    if(mciSendStringA(command,nullptr,0,nullptr))return;
    sprintf(command,"setaudio bw%d volume to %d",channel,int(clamp(level*cfg.Sound.MasterVolume,0,1)*1000));
    mciSendStringA(command,nullptr,0,nullptr);
    sprintf(command,"play bw%d%s",channel,channel?" repeat":"");mciSendStringA(command,nullptr,0,nullptr);
}
void sound(Text file){audio(0,file,cfg.Sound.EffectVolume);}
struct Clip {char dict[128],name[128];int impact;};
Text token(Text src,char* dst,int size){
    while(*src&&*src!='|'&&*src!=','){if(size>1){*dst++=*src;--size;}++src;}
    *dst=0;return *src?src+1:src;
}
Clip clip(Text spec){
    Clip c{};spec=token(spec,c.dict,128);spec=token(spec,c.name,128);
    c.impact=atoi(spec);return c;
}
bool loaded(Text d){
    if(!*d)return false;
    if(call(HAS_ANIM_DICT_LOADED,d))return true;
    call(REQUEST_ANIM_DICT,d);return false;
}
void animate(int actor,Text dict,Text name,int ms,int flags){
    call(TASK_PLAY_ANIM,actor,dict,name,8.f,-6.f,ms,flags,1.f,0,0,0);
}
struct Track {
    char dict[128],name[128];Timer retry;
    void stop(){
        if(*name&&exists(frame.hero))call(STOP_ANIM_TASK,frame.hero,dict,name,-5.f);
        name[0]=0;
    }
    bool play(Text d,Text a,int ms,int flags){
        if(!*a||!loaded(d)||real(GET_ANIM_DURATION,d,a)<=0)return false;
        if(is(name,a)&&is(dict,d)&&(retry.busy()||call(IS_ENTITY_PLAYING_ANIM,frame.hero,d,a,3)))return true;
        stop();save(dict,d);save(name,a);retry.set(180);
        animate(frame.hero,d,a,ms,flags);return true;
    }
    bool spec(Text s,int ms=-1,int flags=49){auto c=clip(s);return play(c.dict,c.name,ms,flags);}
} body,hands;
}
