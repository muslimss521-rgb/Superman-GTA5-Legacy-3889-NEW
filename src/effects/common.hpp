#pragma once
#include "ground_break.hpp"
#include "landing_cracks.hpp"
#include "screen.hpp"
namespace BW::Fx {
Surface visible(Surface s,V pos,float range){
    float z=0;
    if(call(waterHeight,pos,&z)&&(!s.valid||z>s.at.z)){
        if(pos.z<z)return {}; // Do not turn the seabed into a dry impact.
        if(pos.z-z<=range)return {{pos.x,pos.y,z+.025f},up,0,0,true,true};
    }
    if(s.valid)s.at=s.at+s.normal*.017f;
    return s;
}
Surface below(V pos,float range){return visible(solidBelow(pos,range),pos,range);}
enum class Kind {Unknown,Road,Soil,Grass,Metal,Water};
Kind kind(const Surface& s){
    if(s.water)return Kind::Water;
    if(s.object&&vehicle(s.object))return Kind::Metal;
    if(s.match("tarmac")||s.match("tarmac_painted")||s.match("tarmac_pothole")||
       s.match("concrete")||s.match("concrete_pothole")||s.match("concrete_pavement")||s.match("paving_slab"))return Kind::Road;
    if(s.match("grass")||s.match("grass_short")||s.match("grass_long"))return Kind::Grass;
    if(s.match("sand_loose")||s.match("sand_compact")||s.match("sand_wet")||s.match("mud_soft")||
       s.match("dirt_track")||s.match("soil")||s.match("gravel_small")||s.match("mud_hard"))return Kind::Soil;
    if(s.match("metal_solid_small")||s.match("metal_solid_medium")||s.match("metal_solid_large")||
       s.match("metal_hollow_medium")||s.match("metal_hollow_large"))return Kind::Metal;
    return Kind::Unknown;
}
struct Pulse {
    Time start,duration;
    V origin,normal;
    float size;
    void set(V p,V axis,float radius,Time ms){*this={now,ms,p,axis,radius};}
    bool live()const{return duration&&now-start<duration;}
    float phase()const{return duration?clamp(float(now-start)/duration,0,1):1;}
};
struct Budget {
    Time stamps[96];
    int first,count,used;
    bool ready;
    Timer preload;
    void begin(){
        used=0;
        while(count&&now-stamps[first]>=1000){first=(first+1)%96;--count;}
        ready=call(HAS_NAMED_PTFX_ASSET_LOADED,"core")!=0;
        if(!ready&&preload.every(1000))call(REQUEST_NAMED_PTFX_ASSET,"core");
    }
    bool emit(Text name,V p,float scale,bool priority=false,Text asset="core"){
        int cap=int(clamp(cfg.Effects.MaxParticleBurstsPerSecond,0,96));
        if(!priority&&cap>=4)cap-=2;
        if((!ready&&is(asset,"core"))||scale<.025f||count>=cap||used>=clamp(cfg.Effects.MaxParticleBurstsPerFrame,0,12))return false;
        stamps[(first+count)%96]=now;++count;++used;
        bool ok=spark(asset,name,p,clamp(scale,.025f,3));
        if(cfg.Effects.DebugFx&&is(asset,pack))logLine(ok?"FX burst started":"FX burst rejected",name);
        return ok;
    }
};
struct Spread {
    Pulse pulse;
    Kind type;
    float power;
    V drift;
    int bits,clouds;
};
V radial(V axis,float a);
void report(Text effect,int id,Text slot){
    if(!id||cfg.Effects.DebugFx){
        char msg[128];
        sprintf(msg,"%s %s id=%d",effect,slot,id);
        logLine(id?"FX started":"FX rejected",msg);
    }
}
struct Chase {
    int id;
    float range,view,lift,blur,vibration,speed,missing,clearance;
    float fastWeight;
    V groundOffset;
    float groundFov;
    Time blendStart;
    bool blending;
    V orientation,raw;
    Timer reverse;
    bool lockYaw,lockPitch;
    void stabilize(bool back){
        V sample=frame.rotation;
        if(!id){raw=orientation=sample;return;}
        bool pad=!call(KEYBOARD,0);
        auto manual=[&](int axis){
            float epsilon=pad?.12f:.00001f;
            return fabs(real(GET_CONTROL_NORMAL,0,axis))>epsilon||
                   fabs(real(GET_DISABLED_CONTROL_NORMAL,0,axis))>epsilon;
        };
        // GTA can recenter its hidden camera for as long as S is down.
        // Ignore that movement even if it is gradual. Apply only player
        // look deltas until each axis has realigned, also after release.
        auto accept=[&](float last,float previous,float value,int axis,bool& locked){
            if(back)locked=true;
            float error=wrap(value-last);
            if(locked){
                if(!back&&!reverse.busy()&&fabs(error)<.15f){locked=false;return value;}
                if(!manual(axis))return last;
                float delta=wrap(value-previous);
                if(fabs(delta)>60.f)return last;
                float angle=last+delta;
                return axis==1?wrap(angle):clamp(angle,-89.9f,89.9f);
            }
            if(!powered(flight.current))return value;
            float gain=smoothGain(clamp(cfg.Camera.RotationAdapt,.05f,.99f),dt);
            return wrap(last+error*gain);
        };
        V next={accept(orientation.x,raw.x,sample.x,2,lockPitch),0,
                accept(orientation.z,raw.z,sample.z,1,lockYaw)};
        orientation=next;raw=sample;
        frame.aim(next);
    }
    void close(){
        if(id){
            if(!senses.camera)call(RENDER_SCRIPT_CAMS,0,0,0,1,0,0);
            call(DESTROY_CAM,id,0);
        }
        *this={};
    }
    bool clipCamera(V& camera){
        V ray=camera-frame.pos;
        // Exclude river surfaces from camera collisions, retain solid obstacles.
        Contact wall=trace(frame.pos,camera,511 & ~128);
        float distance=ray.length();
        if(wall.hit){
            float available=clamp((wall.point-frame.pos).dot(ray.normal())-.25f,0,distance);
            if(available<1&&(!id||!reverse.busy())){close();return false;}
            clearance=clamp(available,.05f,distance);
        }else if(clearance>0&&clearance<distance){
            // After a wall, ease back out without closing the active camera.
            clearance=clamp(clearance+8.f*dt,0,distance);
            if(clearance>=distance)clearance=0;
        }else clearance=0;
        if(clearance>0)camera=frame.pos+ray.normal()*clearance;
        return true;
    }
    void syncMotion(V delta){
        // SpeedAssist may move the player after aiming. Recheck the new
        // sightline without running the lens or smoothing filters twice.
        if(!id||delta.length()<.001f)return;
        V camera=frame.cam+delta;
        if(!clipCamera(camera))return;
        frame.cam=camera;
        call(SET_CAM_COORD,id,camera);
    }
    void update(){
        auto& c=cfg.Camera;
        // W and S can overlap for a frame (the movement axis reads zero).
        bool back=input.y<-.15f||input.key('S')||flight.current==State::Brake;
        if(back||flight.current==State::BoostExit||
           (!flight.boost.active&&input.y<=.15f&&(powered(flight.current)||cruising(flight.current))))reverse.set(260);
        bool closeView=(frame.cam-frame.pos).length()<1;
        if(!c.FlightFraming||!flight.air||flight.landed||senses.camera||
           input.down[Telescope]||cfg.Reticle.FollowMouse||(closeView&&(!id||!reverse.busy()))){
            close();return;
        }
        stabilize(back);
        // Ignore up to 100 ms of missing motion only while still boosting.
        float sample=flight.motion.cameraSpeed();
        if(sample>1.f){speed=sample;missing=0;}
        else{
            missing+=dt;
            if(!powered(flight.current)||missing>.1f)speed=0;
        }

        // Use the configured speeds as knots, never as a substitute for travel.
        float scale=flight.speedScale();
        float cruise=clamp(cfg.Flight.CruiseSpeed*scale,1,1998);
        float boost=clamp(cfg.Boost.SpeedKmh>0?cfg.Boost.SpeedKmh/3.6f:
                          cfg.Boost.Speed*scale,cruise+1,1999);
        float peak=clamp(cfg.SuperBoost.SpeedKmh>0?cfg.SuperBoost.SpeedKmh/3.6f:
                         cfg.Flight.SupersonicSpeed*scale*clamp(cfg.SuperBoost.SpeedScale,.1f,5),boost+1,2000);
        auto ramp=[&](float lo,float hi){return clamp((speed-lo)/(hi-lo),0,1);};
        float low=ramp(0,cruise),mid=ramp(cruise,boost),high=ramp(boost,peak);
        auto profile=[&](float idle,float forward,float fast,float top){
            return idle+(forward-idle)*low+(fast-forward)*mid+(top-fast)*high;
        };
        float target=profile(c.HoverRange,c.ForwardRange,c.BoostRange,c.SuperBoostRange);
        float startMps=clamp(c.SpeedFovStartMps,0,2999);
        // Interpret the profile's distance increment as metres per speed
        // interval above the speed threshold. Keep the existing FOV knots.
        float extra=clamp((speed-startMps)/clamp(startMps,1,3000),0,12);
        target=clamp(target+extra*clamp(c.SpeedRangeGain,0,4),2,clamp(c.MaxRange,2,12));
        float full=clamp(c.FullSpeedFxMps,startMps+1,3000);
        float maxView=clamp(c.MaxFlightFov,40,85);
        float base=profile(c.HoverView,c.ForwardView,c.BoostView,c.SuperBoostView);
        float angle=clamp(base+clamp(c.SpeedFovGain,0,45)*ramp(startMps,full),40,maxView);
        if(!id){
            range=clamp((frame.cam-frame.pos).length(),2,12);
            view=clamp(real(GET_GAMEPLAY_CAM_FOV),40,maxView);
        }else if((!flight.boost.active&&input.y<=.15f&&powered(flight.current))||flight.current==State::BoostExit||
                 flight.current==State::Brake||flight.current==State::AirStop){
            // Releasing Shift mid-ramp must not widen the lens while braking.
            if(angle>view)angle=view;
            if(target>range)target=range;
        }
        float seconds=angle<view?(speed>=boost?c.SuperReturnSeconds:c.ReturnSeconds):
                      speed>boost?c.SuperSeconds:c.BoostSeconds;
        float gain=filterGain(2.302585f/clamp(seconds,.03f,3));
        range+=clamp((target-range)*gain,-8.f*dt,8.f*dt);
        view+=(angle-view)*gain;
        float intensity=ramp(cruise,clamp(full,cruise+1,3000));
        float shake=low*clamp(c.FlightShakeMax,0,3);
        shake+=(clamp(c.FastFlightShakeMax,0,3)-shake)*intensity;
        float fxGain=filterGain(12);
        vibration+=(clamp(c.Vibration*shake,0,.03f)-vibration)*fxGain;
        blur+=(clamp(c.BoostBlur,0,1)*intensity-blur)*fxGain;
        float fov=view;
        // The aim ray stays fixed. Offset the camera in its own basis so a
        // change in pitch, FOV or display aspect never swaps shoulders.
        float weight=powered(flight.current)?1.f:0.f;
        float adapt=filterGain(2302.585f/clamp(c.PoseBlendMs,100,2000));
        fastWeight+=(weight-fastWeight)*adapt;
        float span=2.f*range*float(tan(fov*rad*.5f));
        float side=span*clamp(c.FastFrameSide,-.16f,.16f);
        V camera=frame.pos-frame.dir*range+frame.right*(.48f+(side-.48f)*fastWeight);
        V eye=frame.eye-camera;
        float depth=eye.dot(frame.dir);
        float desired=0;
        if(depth>0&&(frame.eye-frame.pos).length()<1.6f)
            desired=clamp(eye.dot(frame.vertical)-.04f*depth*float(tan(fov*rad*.5f)),-.85f,.85f);
        float height=clamp(c.FastHeight,0,2.5f);
        if(c.FastFrameDrop>0)height=clamp(span*clamp(c.FastFrameDrop,0,.2f),0,height);
        desired+=(height-desired)*fastWeight;
        lift+=(desired-lift)*filterGain(10);
        camera=camera+frame.vertical*(lift+vibration*sine(float(now%1000)*.024f*3.141593f));
        // Begin exactly at the outgoing gameplay camera. Keep the offset
        // in view space so the handover follows live input and horizontal lift.
        if(!id&&flight.current==State::TakeOff){
            V offset=frame.cam-frame.pos;
            groundOffset={offset.dot(frame.right),offset.dot(frame.dir),offset.dot(frame.vertical)};
            groundFov=clamp(real(GET_GAMEPLAY_CAM_FOV),25,100);
            blendStart=now;blending=true;
        }
        if(blending){
            float t=clamp(float(now-blendStart)/clamp(cfg.AnimationBlending.GroundTakeOff,100,750),0,1);
            float weightIn=t*t*(3-2*t);
            V startPos=frame.pos+frame.right*groundOffset.x+frame.dir*groundOffset.y+frame.vertical*groundOffset.z;
            camera=startPos+(camera-startPos)*weightIn;
            fov=groundFov+(fov-groundFov)*weightIn;
            blending=t<1;
        }
        if(!clipCamera(camera))return;
        bool start=!id;
        if(start)id=call(CREATE_CAM,"DEFAULT_SCRIPTED_CAMERA",1);
        if(!id)return;
        // Combat and eye beams must trace from the same camera as the HUD.
        frame.cam=camera;
        call(SET_CAM_COORD,id,camera);
        call(SET_CAM_ROT,id,frame.rotation,2);
        call(SET_CAM_FOV,id,fov);
        call(0x16A96863A17552BBULL,id,0); // Clear any previous sonic focus pulse.
        call(0x6F0F77FBA9A8F2E6ULL,id,blur);
        if(start)call(RENDER_SCRIPT_CAMS,1,0,0,1,0,0);
    }
};
constexpr Word loopEntity=0x1AE42C1660FD6517ULL;
V localFx(V world){return vector(GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS,frame.hero,world);}
struct TrailSource {int bone,foot;bool inner;Text label;};
constexpr TrailSource trailSources[]={
    {14201,0,false,"left foot outer"}, {52301,1,false,"right foot outer"},
    {14201,0,true, "left foot inner"}, {52301,1,true, "right foot inner"},
    {18905,-1,false,"left hand"},      {57005,-1,false,"right hand"}
};
constexpr int trailCount=sizeof(trailSources)/sizeof(trailSources[0]);
struct FlightLoop : Loop {
    bool world;
    void stop(){Loop::stop();world=false;}
};
bool screenAllowed(){return cfg.Effects.ScreenFlightFx>0&&Screen::available();}
bool legPoint(int bone,float localZ,V correction,V& pos){
    pos=vector(GET_PED_BONE_COORDS,frame.hero,bone,0.f,0.f,localZ);
    // Some skeleton updates still expose the pre-SpeedAssist bone.
    if((pos-frame.pos).length()>2.f)pos=pos+correction;
    return (pos-frame.pos).length()<=2.f;
}
bool limbPoint(int i,V correction,V& point){
    const auto& src=trailSources[i];
    return legPoint(src.bone,src.foot>=0?-.055f:0.f,correction,point);
}
struct Runtime {
    Timer status;
    bool custom,requestedPack;
    Loop spray,condensation;
    V mistPoint;
    float mistAlpha,mistSize;
    Timer cloudRetry;
    Timer sprayRetry,waterMist,packGrace;
    struct WaveClock {
        Time start;
        bool started;
        Timer ringRetry,fastRetry,slowRetry;
    } waveClock;
    float trailSpeed,sonicSpeed;
    FlightLoop trails[trailCount],ring,echo; Timer retry[trailCount];
    Chase chase;
    FlightLoop slowWave;
    bool fading;
    Time fadeStart;
    float lastAlpha,trailSize;
    V trailAxis;
    bool usingScreen,projectedRing;
    int projectedFeet,projectedHands,projectedLenses,projectedCuts;
    Timer logRetry;
    unsigned lostFeet[2],failedStarts;
    Timer preload;
    bool submerged,waterKnown,hadWake,waveValid;
    float lastGap,waveZ;
    Timer splash;
    float wakePower;
    Budget budget;
    Spread launch,slam;
    Pulse cloud,sonic,ripple,brake,prints[6];
    bool waterContact;
    GroundBreaks ground;
    LandingCracks cracks;
    Timer wash,step,pass,volumeTick;
    int foot,wind,volume;
    float gain,azimuth,speed,bend;
    V axis,side,lastPos;
    Time sample;
    bool sampled,wasSuper,wasPowered,braking;
    unsigned fronts,stops,landings[4];
} fx;
bool groundProp(int id){
    for(auto& m:fx.ground.marks)if(id&&id==m.id&&m.owned())return true;
    return false;
}
V radial(V axis,float a){
    V x=cross(axis,fabs(axis.z)>.95f?V{0,1,0}:up).normal();
    return x*cosine(a)+cross(axis,x)*sine(a);
}
void arc(V p,V axis,float radius,int opacity){
    for(int i=0;i<24;i++)if(i%6!=0)
        line(p+radial(axis,i*15*rad)*radius,p+radial(axis,(i+1)*15*rad)*radius,200,222,231,opacity);
}
bool dust(Kind k,V p,float scale,bool priority=false){
    Text name="ent_dst_dust";
    if(k==Kind::Water)name="water_splash_ped_wade";
    if(k==Kind::Grass)name="ent_amb_wind_grass_dir";
    if(k==Kind::Metal||k==Kind::Unknown)scale*=.23f;
    if(k==Kind::Soil)scale*=1.24f;
    return fx.budget.emit(name,p,scale,priority);
}
void wind(int mode){
    if(flight.air&&cfg.Sound.Enabled&&fx.wind!=mode){
        if(!mode)audio(4,fx.wind==2?"fasterFlight_fadeoff":"fastFlight_fadeoff",cfg.Sound.FlightVolume);
        else audio(4,mode==2?"supersonicStart":"fastFlight_start",cfg.Sound.FlightVolume);
        Text file=mode==2?"fasterFlight_loop":"fastFlight_loop";
        if(!mode||!audio(1,file,0))audio(1,"flight_loop",0);
        fx.volume=-1;fx.volumeTick={};
    }
    fx.wind=mode;
    if(!flight.air){fx.gain=0;fx.volume=0;fx.volumeTick={};return;}
    if(!cfg.Sound.Enabled)return;
    float target=mode?clamp(cfg.Effects.WindGain,1,4)*(mode==2?1.2f:1.f):1;
    fx.gain+=(target-fx.gain)*filterGain(17);
    int volume=int(clamp(cfg.Sound.MasterVolume*cfg.Sound.FlightVolume*fx.gain,0,1)*1000+.5f);
    if(fx.volume==volume||!fx.volumeTick.every(32))return;
    fx.volume=volume;
    sprintf(command,"setaudio bw1 volume to %d",volume);
    mciSendStringA(command,nullptr,0,nullptr);
}
bool preferScreen(){return cfg.Effects.ScreenFlightFx==2&&Screen::available();}
}
#include "native_wake.hpp"
#include "native_landing.hpp"
namespace BW::Fx {
void reset(){
    if(auto* boat=Wake::current())boat->Shutdown();
    if(Impact::current)Impact::current->Shutdown();
    Screen::submit({},now);
    if(flight.air&&cfg.Sound.Enabled&&fx.volume){
        mciSendStringA("setaudio bw1 volume to 0",nullptr,0,nullptr);
    }
    audio(4);
    fx.ground.reset();
    fx.chase.close();
    fx.condensation.stop();fx.slowWave.stop();
    for(auto& trail:fx.trails)trail.stop();
    fx.ring.stop();fx.echo.stop();fx.spray.stop();
    if(fx.requestedPack)call(unloadPack,pack);
    fx={};events={};
}
}
