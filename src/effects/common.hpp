#pragma once
namespace BW::Fx {
Surface visible(Surface s,V pos,float range){
    float z=0;
    if(call(waterHeight,pos,&z)&&pos.z>=z&&pos.z-z<=range&&(!s.valid||z>s.at.z))
        return {{pos.x,pos.y,z+.025f},up,0,0,true,true};
    if(s.valid)s.at=s.at+s.normal*.017f;
    return s;
}
Surface below(V pos,float range){return visible(solidBelow(pos,range),pos,range);}
enum class Kind {Unknown,Road,Soil,Grass,Metal,Water};
Kind kind(const Surface& s){
    if(s.water)return Kind::Water;
    if(s.object&&vehicle(s.object))return Kind::Metal;
    if(s.match("tarmac")||s.match("tarmac_painted")||s.match("tarmac_pothole")||
       s.match("concrete")||s.match("concrete_pothole")||s.match("paving_slab"))return Kind::Road;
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
        if(!ready||scale<.025f||count>=cap||used>=clamp(cfg.Effects.MaxParticleBurstsPerFrame,0,12))return false;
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
constexpr Word drawPoly=0xAC26716048436851ULL;
void mistQuad(V a,V b,V c,V d,int alpha){
    if(alpha<1)return;
    call(drawPoly,a,b,c,221,231,236,alpha);
    call(drawPoly,a,c,d,221,231,236,alpha);
    call(drawPoly,c,b,a,221,231,236,alpha);
    call(drawPoly,d,c,a,221,231,236,alpha);
}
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
    float range,view,lift,blur;
    void close(){
        if(id){
            if(!senses.camera)call(RENDER_SCRIPT_CAMS,0,0,0,1,0,0);
            call(DESTROY_CAM,id,0);
        }
        *this={};
    }
    void update(bool active,bool super){
        auto& c=cfg.Camera;
        if(!c.FlightFraming||!flight.air||flight.landed||senses.camera||
           input.down[Telescope]||cfg.Reticle.FollowMouse||(frame.cam-frame.pos).length()<1){
            close();return;
        }
        // Mode changes drive the lens. One dropped physics sample cannot pump the zoom.
        if(flight.current==State::BoostExit&&flight.secondShift.busy()&&input.y>.15f)active=true;
        float forward=active||input.y>.15f||cruising(flight.current)?1.f:0.f;
        float b=active?1.f:0.f,high=super?1.f:0.f;
        auto profile=[&](float idle,float cruise,float fast,float peak){
            return super?peak:active?fast:forward?cruise:idle;
        };
        float target=clamp(profile(c.HoverRange,c.ForwardRange,c.BoostRange,c.SuperBoostRange),2,12);
        float angle=clamp(profile(c.HoverView,c.ForwardView,c.BoostView,c.SuperBoostView),40,85);
        if(!id){range=clamp((frame.cam-frame.pos).length(),2,12);view=real(GET_GAMEPLAY_CAM_FOV);}
        float seconds=target<range?(active&&!super?c.SuperReturnSeconds:c.ReturnSeconds):super?c.SuperSeconds:c.BoostSeconds;
        float gain=filterGain(2.302585f/clamp(seconds,.03f,3));
        range+=(target-range)*gain;
        view+=(angle-view)*gain;
        float fov=view;
        V camera=frame.pos-frame.dir*range+frame.right*.48f;
        // Match the ground screenshot: eyes about 2% of screen height above
        // centre. Filter animation bob and leave the actual aiming axis alone.
        V eye=frame.eye-camera;
        float depth=eye.dot(frame.dir);
        float desired=0;
        if(depth>0&&(frame.eye-frame.pos).length()<1.6f)
            desired=clamp(eye.dot(frame.vertical)-.04f*depth*float(tan(fov*rad*.5f)),-.85f,.85f);
        lift+=(desired-lift)*filterGain(10);
        camera=camera+frame.vertical*(lift+high*clamp(c.Vibration,0,.03f)*sine(float(now%1000)*.024f*3.141593f));
        V ray=camera-frame.pos;
        // Exclude river surfaces from camera collisions, retain solid obstacles.
        Contact wall=trace(frame.pos,camera,511 & ~128);
        if(wall.hit){
            float available=clamp((wall.point-frame.pos).dot(ray.normal())-.25f,0,ray.length());
            if(available<1){close();return;}
            camera=frame.pos+ray.normal()*available;
        }
        bool start=!id;
        if(start)id=call(CREATE_CAM,"DEFAULT_SCRIPTED_CAMERA",1);
        if(!id)return;
        // Combat and eye beams must trace from the same camera as the HUD.
        frame.cam=camera;
        call(SET_CAM_COORD,id,camera);
        call(SET_CAM_ROT,id,frame.rotation,2);
        call(SET_CAM_FOV,id,fov);
        call(0x16A96863A17552BBULL,id,0); // Clear any previous sonic focus pulse.
        blur=clamp(c.BoostBlur,0,1)*b*(.45f+.55f*high);
        call(0x6F0F77FBA9A8F2E6ULL,id,blur);
        if(start)call(RENDER_SCRIPT_CAMS,1,0,0,1,0,0);
    }
};
struct Segment {V a,b;};
struct WakePoint {V pos,side;float power;Time time;};
constexpr Word loopEntity=0x1AE42C1660FD6517ULL;
struct Vapor {
    Loop emitter;
    Timer retry;
    void stop(){emitter.stop();retry={};}
    void follow(V offset,V rotation,float scale,float alpha){
        if(emitter.id&&!call(loopAlive,emitter.id))emitter.id=0;
        if(!emitter.id&&retry.every(90)){
            call(SELECT_PARTICLE,"core");
            emitter.id=call(loopEntity,"ent_amb_steam",frame.hero,offset,rotation,scale,0,0,0);
        }
        if(!emitter.id)return;
        call(loopOffsets,emitter.id,offset,rotation);
        call(loopScale,emitter.id,scale);
        call(loopAlpha,emitter.id,alpha);
    }
};
V localFx(V world){return vector(GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS,frame.hero,world);}
struct Runtime {
    Vapor jets[4],halo[12];
    Timer status;
    int peakCloud;
    bool gotRing;
    bool custom,requestedPack,customFront;
    Loop spray;
    Timer sprayRetry,trailHold,ringRetry;
    float trailSpeed;
    Loop trails[4],ring,echo; Timer retry[4];
    Chase chase;
    Loop slowWave;
    bool attemptedSlow,fading;
    Time fadeStart;
    float lastAlpha;
    bool attemptedEcho;
    bool loaded,attemptedRing; int requests;
    Timer preload;
    bool submerged,waterKnown;
    float lastGap;
    Timer splash;
    WakePoint foam[28];
    int foamCount;
    Budget budget;
    Spread launch,slam;
    Pulse cloud,cracks,sonic,ripple,brake,prints[6];
    bool waterContact;
    int crackObject;V crackAnchor;
    Segment pattern[36];int segments,ray;
    Timer wash,step,pass,volumeTick;
    int foot,wind,volume;
    float gain,azimuth,speed,bend;
    V axis,side,lastPos;
    Time sample;
    bool sampled,wasSuper,wasPowered,braking;
    unsigned fronts,stops,landings[4];
} fx;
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
void reset(){
    if(flight.air&&cfg.Sound.Enabled&&fx.volume){
        mciSendStringA("setaudio bw1 volume to 0",nullptr,0,nullptr);
    }
    audio(4);
    fx.chase.close();
    fx.slowWave.stop();
    for(auto& jet:fx.jets)jet.stop();
    for(auto& puff:fx.halo)puff.stop();
    for(auto& trail:fx.trails)trail.stop();
    fx.ring.stop();fx.echo.stop();fx.spray.stop();
    if(fx.requestedPack)call(unloadPack,pack);
    if(fx.requests)call(unloadPack,vapor);
    fx={};events={};
}
}
