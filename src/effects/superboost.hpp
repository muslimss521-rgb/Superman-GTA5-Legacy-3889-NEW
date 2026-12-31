#pragma once
namespace BW::Fx {
V particleRotation(V axis){
    return {float(asin(clamp(axis.z,-1,1)))/rad-90.f,0,float(atan2(-axis.x,axis.y))/rad};
}
void wave(Loop& loop,bool& attempted,Time age,float gain){
    float t=clamp(float(age)/fx.sonic.duration,0,1);
    float radius=.78f+fx.sonic.size*(.26f*t+.74f*t*t);
    float fade=gain*(1-t*t)*(1-t*t);
    V axis=fx.sonic.normal;
    bool echo=&loop!=&fx.ring;
    V center=fx.sonic.origin-axis*(echo?.38f:0.f);
    if(fx.customFront){
        // Keep native particles small and align their local Z with velocity.
        if(echo&&!cfg.Effects.AirDistortion)return;
        float scale=(echo?.24f:1.f)*clamp(cfg.Effects.SonicBoomFXSize,.05f,4);
        V rotation=particleRotation(axis);
        if(!attempted&&fx.custom){
            attempted=true;
            Text name=!echo?"sonic_boom":&loop==&fx.echo?"air_distortion":"air_distortion_slower";
            call(SELECT_PARTICLE,pack);
            loop.id=call(loopAt,name,center,rotation,scale,0,0,0,0);
            report(name,loop.id,"wave");
        }
        if(loop.id&&call(loopAlive,loop.id)){
            call(loopOffsets,loop.id,center,rotation);
            call(loopAlpha,loop.id,fade*(echo?.28f:clamp(cfg.Effects.SonicBoomFXAlpha,0,1)));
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
        report("bw_pressure",loop.id,"wave");
    }
    if(loop.id&&call(loopAlive,loop.id)){
        call(loopOffsets,loop.id,center,V{});
        call(loopScale,loop.id,radius);
        call(loopAlpha,loop.id,.36f*fade*facing*facing);
    }else{
        loop.id=0;
    }
}
void clearWave(){
    fx.ring.stop();fx.echo.stop();fx.slowWave.stop();
    fx.sonic={};
}
// Sweep an irregular conical band behind the shoulders. Both lips of the
// front expand, so a side view shows depth instead of a screen-space disc.
void condensation(Time age,int delay,bool second){
    if(!cfg.Effects.RingMist||age<Time(clamp(delay,0,1000)))return;
    float t=clamp((float(age)-delay)/clamp(float(fx.sonic.duration)-delay,1,1000),0,1);
    float envelope=clamp(t*9,0,1)*(1-t*t);
    float gain=cfg.Effects.SonicBoomFXAlpha*(second?.65f:1.f);
    int alpha=int(100*clamp(gain,0,1)*envelope);
    if(!alpha)return;
    V axis=fx.sonic.normal;
    V center=fx.sonic.origin-axis*(second?.48f:0.f);
    float radius=.36f+fx.sonic.size*(second?.52f:.63f)*t;
    float depth=(.65f+.45f*t)*(second?.62f:1.f);
    int n=dt>.033f?12:20;
    V inner{},outer{};
    V x=radial(axis,0),y=cross(axis,x);
    for(int i=0;i<=n;++i){
        float a=6.2831853f*i/n;
        V outward=x*cosine(a)+y*sine(a);
        float turbulence=.06f*sine(a*5+t*9)+.035f*cosine(a*3-t*5);
        V edge=center+outward*(radius+turbulence);
        V tail=center-axis*(depth+turbulence)+outward*(radius+.32f+2*turbulence);
        if(i)mistQuad(inner,edge,tail,outer,int(alpha*(.72f+2*turbulence)));
        inner=edge;outer=tail;
    }
}
void flightPostFx(Time age){
    auto& c=fx.chase;
    if(!c.id)return;
    float t=float(age);
    float fade=clamp((350-t)/150.f,0,1);
    float impulse=clamp(1-t/110.f,0,1);
    if(cfg.Flight.SonicCameraShake&&impulse>0)
        call(SET_CAM_FOV,c.id,c.view+impulse*1.6f);
    if(t>=60&&t<300){
        float focus=clamp(1-float(fabs(t-135))/100,0,1)*clamp(cfg.Effects.PulseBlur,0,1);
        if(focus>0){
            call(0x16A96863A17552BBULL,c.id,1); // shallow depth of field
            call(0x3FA4BF0A7AB7DE2CULL,c.id,.5f);
            call(0xEDD91296CD01AEE0ULL,c.id,c.range+2.f);
            call(0x5EE29B4D7D5DF897ULL,c.id,focus);
            call(0xA13B0222F3D94A94ULL); // high quality focus for this frame
        }
    }
    if(t>=60){
        float blur=clamp((t-60)/60,0,1)*fade;
        call(0x6F0F77FBA9A8F2E6ULL,c.id,clamp(c.blur+cfg.Effects.PulseBlur*blur,0,1));
    }
    // A brief warm wash approximates the exposure flash without a global timecycle override.
    float flash=clamp(1-float(fabs(t-120))/60.f,0,1);
    int alpha=int(flash*clamp(cfg.Effects.FlashAlpha,0,100));
    if(alpha)call(DRAW_LIGHT_WITH_RANGE,frame.pos+up*.5f,230,245,255,4.5f,alpha*.10f);
    if(alpha)call(DRAW_RECT,.5f,.5f,1.f,1.f,255,248,235,alpha,0);
}
void superboost(bool active,V axis,float speed){
    auto& e=cfg.Effects;
    if(speed<320.f||!flight.air)fx.wasSuper=false;
    if(!active){clearWave();return;}
    if(!fx.wasSuper&&speed>=343.f){
        clearWave();
        fx.customFront=fx.custom;
        fx.sonic.set(frame.pos,axis,(3.2f+clamp(speed/modeSpeed(true),0,1))*clamp(e.SonicBoomFXSize,.1f,2),
                     Time(clamp(e.SuperBoostConeMs,0,1000)));
        fx.wasSuper=true;fx.attemptedRing=fx.attemptedEcho=fx.attemptedSlow=false;++fx.fronts;
        if(!audio(0,"sonic_boom_v2",cfg.Sound.EffectVolume))sound("sonic_boom");
        if(cfg.Flight.SonicCameraShake&&!fx.chase.id)shake(.2f);
    }
    Time age=now-fx.sonic.start;
    if(!fx.sonic.live()){fx.ring.stop();fx.echo.stop();fx.slowWave.stop();return;}
    flightPostFx(age);
    float phase=fx.sonic.phase();
    if(phase<.78f){
        if(speed>1)fx.sonic.normal=axis;
        fx.sonic.origin=frame.pos+fx.sonic.normal*(.48f-5.8f*phase*phase);
    }
    condensation(age,e.RingDelayMs,false);
    condensation(age,e.SecondRingDelayMs,true);
    auto layer=[&](Loop& loop,bool& attempted,int delay,float gain){
        Time start=Time(clamp(delay,0,1000));
        if(age>=start)wave(loop,attempted,age-start,gain);
    };
    if(fx.customFront){
        layer(fx.echo,fx.attemptedEcho,e.DistortionDelayMs,1);
        layer(fx.ring,fx.attemptedRing,e.RingDelayMs,1);
        layer(fx.slowWave,fx.attemptedSlow,e.SecondRingDelayMs,.75f);
    }else{
        layer(fx.ring,fx.attemptedRing,0,1);
        layer(fx.echo,fx.attemptedEcho,80,.83f);
    }
}
}
