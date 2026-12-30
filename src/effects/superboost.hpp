#pragma once
namespace BW::Fx {
// Transport the transverse basis during turns, including vertical flight.
V frontRight(V axis,V previous){
    V side=previous-axis*previous.dot(axis);
    if(side.length()<.05f)side=radial(axis,0);
    return side.normal();
}
struct VaporSlice {
    V p[5];
    float density;
};
VaporSlice frontSlice(V center,V axis,V side,float radius,float phase,float angle){
    V outward=side*cosine(angle)+cross(axis,side)*sine(angle);
    float eddy=sine(5*angle+phase)+.47f*cosine(11*angle-phase);
    float curl=sine(7*angle-phase*1.6f+.8f*eddy);
    float thickness=(.085f+.105f*radius)*(1+.23f*eddy);
    float depth=clamp(.19f+.32f*radius,.2f,1.35f);
    V crest=center+outward*(radius*(1+.024f*eddy))+axis*(depth*.12f*curl);
    VaporSlice s{};
    // Leading haze, compressed lip and two expanding layers of trailing vapour.
    s.p[0]=crest-outward*(1.55f*thickness)+axis*(.33f*depth);
    s.p[1]=crest-outward*(.48f*thickness)+axis*(.16f*depth);
    s.p[2]=crest;
    s.p[3]=crest+outward*(.56f*thickness)-axis*(depth*(.38f+.1f*curl));
    s.p[4]=crest+outward*(thickness*(1.5f+.28f*curl))-axis*(depth*(1+.18f*eddy));
    s.density=clamp(.69f+.18f*eddy+.2f*curl,.18f,1);
    return s;
}
void pressureBand(V center,V axis,float radius,float fade,float phase){
    constexpr int segments=32;
    constexpr float opacity[]={16,66,42,13};
    V right=frontRight(axis,fx.waveRight);
    VaporSlice first=frontSlice(center,axis,right,radius,phase,0),prev=first;
    for(int i=1;i<=segments;i++){
        VaporSlice next=i==segments?first:frontSlice(center,axis,right,radius,phase,i*(360.f/segments)*rad);
        for(int k=0;k<4;k++){
            V a=prev.p[k],b=next.p[k],c=next.p[k+1],d=prev.p[k+1];
            float depth=(((a+b+c+d)*.25f)-frame.cam).dot(frame.dir);
            float nearFade=clamp((depth-.45f)/.95f,0,1);
            mistQuad(a,b,c,d,int(opacity[k]*fade*nearFade*(prev.density+next.density)*.5f));
        }
        prev=next;
    }
}
// The white shell follows the shoulders. Its wake drifts out of a turn.
// Transport the basis to avoid flipping the seam during vertical manoeuvres.
void condensation(bool air,bool active,V axis,float speed){
    auto& e=cfg.Effects;
    if(!air||!e.SuperBoost){
        fx.condensation=0;fx.release={};fx.entry={};fx.inSuper=false;return;
    }
    if(active&&speed>1){
        if(!fx.inSuper){
            fx.coneRight=frontRight(axis,frame.right);
            fx.drift={};
            if(cfg.Flight.SonicBoom&&e.SuperBoostConeMs>0)
                fx.entry.set(frame.pos,axis,2.4f,300);
        }else{
            V change=fx.coneAxis-axis;
            V lateral=change-axis*change.dot(axis);
            V lag=lateral*(.16f/clamp(dt,.001f,.1f));
            if(lag.length()>.55f)lag=lag.normal()*.55f;
            fx.drift=fx.drift+(lag-fx.drift)*filterGain(12);
        }
        fx.coneAxis=axis;
        fx.coneRight=frontRight(axis,fx.coneRight);
        fx.inSuper=true;fx.release={};
        float target=.38f+.62f*clamp(speed/modeSpeed(true),0,1);
        fx.condensation+=(target-fx.condensation)*filterGain(14);
        if(fx.entry.live()){
            float t=fx.entry.phase();
            pressureBand(frame.pos+axis*(.48f-.8f*t),axis,.48f+fx.entry.size*t,
                         .86f*(1-t*t),t*3);
        }
    }else{
        if(fx.inSuper){
            fx.release.set(frame.pos,fx.coneAxis,fx.condensation,
                           e.Brake?Time(clamp(e.BrakeFadeMs,0,500)):0);
            fx.inSuper=false;fx.entry={};
        }
        if(!fx.release.live()){fx.condensation=0;return;}
        float t=fx.release.phase();
        fx.condensation=fx.release.size*(1-t*t);
    }
    if(e.ConeDensity<=0)return;
    float spread=fx.release.live()?fx.release.phase():0;
    float density=clamp(e.ConeDensity,0,2)*fx.condensation;
    V forward=fx.coneAxis,right=fx.coneRight,vertical=cross(forward,right);
    float phase=float(now%4000)*.0015707963f*4;
    constexpr int segments=16;
    constexpr float radius[]={.29f,.49f,.69f,.92f,1.21f,1.55f};
    constexpr float opacity[]={14,46,34,17,6};
    V previous[6]{};
    for(int i=0;i<=segments;i++){
        float a=i*(360.f/segments)*rad;
        V outward=right*cosine(a)+vertical*sine(a);
        float curl=sine(5*a+phase)+.45f*cosine(3*a-phase);
        V edge[6];
        for(int j=0;j<6;j++){
            float t=j*.2f;
            float size=radius[j]*(.86f+.2f*fx.condensation+.08f*curl+spread*.8f);
            float depth=.57f-t*(1.55f+.52f*fx.condensation+.22f*curl)-spread*.45f;
            edge[j]=frame.pos+forward*depth+outward*size+fx.drift*(t*t*1.6f);
            if(!i||!j)continue;
            float nearFade=clamp((edge[j]-frame.cam).dot(frame.dir)-.8f,0,1);
            mistQuad(previous[j-1],edge[j-1],edge[j],previous[j],
                     int(opacity[j-1]*density*(.83f+.16f*curl)*nearFade));
        }
        for(int j=0;j<6;j++)previous[j]=edge[j];
    }
}
void wave(Loop& loop,bool& attempted,Time age,float gain){
    float t=float(age)/fx.sonic.duration;
    float radius=.78f+fx.sonic.size*(.26f*t+.74f*t*t);
    float fade=gain*(1-t*t)*(1-t*t);
    V axis=fx.sonic.normal;
    bool echo=&loop==&fx.echo;
    V center=fx.sonic.origin-axis*(echo?.38f:0.f);
    // Always draw both fronts, even when a live PTFX handle emits nothing.
    pressureBand(center,axis,radius,fade,t*4.5f+(echo?2.3f:0.f));
    if(fx.customFront){
        // Keep native particles small and align their local Z with velocity.
        if(echo&&!cfg.Effects.AirDistortion)return;
        float scale=(echo?.14f:.25f)*clamp(cfg.Effects.SonicBoomFXSize,.05f,4);
        V rotation={float(asin(clamp(axis.z,-1,1)))/rad-90.f,0,
                    float(atan2(-axis.x,axis.y))/rad};
        if(!attempted&&fx.custom){
            attempted=true;
            Text name=echo?"air_distortion":"sonic_boom";
            call(SELECT_PARTICLE,pack);
            loop.id=call(loopAt,name,center,rotation,scale,0,0,0,0);
            if(!loop.id)logLine("Flight particle failed to start",name);
        }
        if(loop.id&&call(loopAlive,loop.id)){
            call(loopOffsets,loop.id,center,rotation);
            call(loopAlpha,loop.id,fade*(echo?.18f:.38f));
            return;
        }
        loop.id=0;
        return;
    }
    // The optional sprite supplies fine turbulence only when seen along the axis.
    float facing=clamp((fabs(axis.dot(frame.dir))-.68f)/.32f,0,1);
    if(!fx.customFront&&fx.loaded&&!attempted){
        attempted=true;
        call(SELECT_PARTICLE,vapor);
        loop.id=call(loopAt,"bw_pressure",center,V{},radius,0,0,0,0);
        if(!loop.id)logLine("bw_pressure failed to start");
    }
    if(loop.id&&call(loopAlive,loop.id)){
        call(loopOffsets,loop.id,center,V{});
        call(loopScale,loop.id,radius);
        call(loopAlpha,loop.id,.36f*fade*facing*facing);
    }else{
        loop.id=0;
    }
}
void superboost(bool active,V axis,float speed){
    // Rearm below Mach 1 with hysteresis so noise cannot retrigger the pair.
    if(speed<320.f)fx.wasSuper=false;
    if(active&&!fx.wasSuper&&speed>=343.f){
        fx.ring.stop();fx.echo.stop();
        fx.customFront=fx.custom;
        fx.sonic.set(frame.pos,axis,(3.2f+clamp(speed/modeSpeed(true),0,1))*clamp(cfg.Effects.SonicBoomFXSize,.1f,2),
                     Time(clamp(cfg.Effects.SuperBoostConeMs,0,1000)));
        fx.waveRight=frontRight(axis,frame.right);
        fx.wasSuper=true;fx.attemptedRing=fx.attemptedEcho=false;++fx.fronts;
    }
    if(!active){fx.wasSuper=false;fx.sonic={};}
    Time age=now-fx.sonic.start,delay=Time(clamp(cfg.Effects.SecondRingDelayMs,0,500));
    if(!fx.sonic.duration||age>=fx.sonic.duration+delay){
        fx.ring.stop();fx.echo.stop();fx.sonic.duration=0;return;
    }
    // A stationary front would pass behind the chase camera in one frame.
    if(speed>1)fx.sonic.normal=axis;
    fx.waveRight=frontRight(fx.sonic.normal,fx.waveRight);
    fx.sonic.origin=frame.pos+fx.sonic.normal*(.65f-.85f*fx.sonic.phase());
    if(fx.sonic.live())wave(fx.ring,fx.attemptedRing,age,1);
    else fx.ring.stop();
    if(age>=delay)wave(fx.echo,fx.attemptedEcho,age-delay,.83f);
}
}
