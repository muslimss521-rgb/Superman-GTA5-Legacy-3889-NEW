#pragma once
namespace BW::Fx {
V particleRotation(V axis){
    return {float(asin(clamp(axis.z,-1,1)))/rad-90.f,0,float(atan2(-axis.x,axis.y))/rad};
}
void wave(Loop& loop,bool& attempted,Time age,float gain){
    // Delayed layers finish together, including when a custom delay is configured.
    Time delay=now-fx.sonic.start-age;
    float t=clamp(float(age)/(fx.sonic.duration-delay),0,1);
    float radius=.78f+fx.sonic.size*(.26f*t+.74f*t*t);
    float fade=gain*(1-t*t)*(1-t*t);
    V axis=fx.sonic.normal;
    bool echo=&loop!=&fx.ring;
    V center=fx.sonic.origin-axis*(echo?.38f:0.f);
    if(fx.customFront){
        // Keep native particles small and align their local Z with velocity.
        if(echo&&!cfg.Effects.AirDistortion)return;
        float scale=(echo?.24f:1.f)*clamp(cfg.Effects.SonicBoomFXSize,.05f,4);
        V offset=localFx(center);
        V rotation=particleRotation((localFx(center+axis)-offset).normal());
        // Retry only the missing main emitter, without replaying camera or audio.
        float depth=(center-frame.cam).dot(frame.dir);
        if(!echo&&loop.id&&!call(loopAlive,loop.id))loop.id=0;
        if(!echo&&!loop.id&&depth>0&&!fx.ringRetry.busy())attempted=false;
        if(!attempted&&fx.custom){
            if(!echo)fx.ringRetry.set(50);
            attempted=true;
            Text name=!echo?"sonic_boom":&loop==&fx.echo?"air_distortion":"air_distortion_slower";
            call(SELECT_PARTICLE,pack);
            loop.id=call(loopEntity,name,frame.hero,offset,rotation,scale,0,0,0);
            report(name,loop.id,"wave");
        }
        if(loop.id&&(!echo||call(loopAlive,loop.id))){
            call(loopOffsets,loop.id,offset,rotation);
            if(!echo)fx.gotRing=true;
            float opacity=echo?fade*.28f:clamp(cfg.Effects.SonicBoomFXAlpha,0,1)*clamp(1.f+depth,0,1);
            call(loopAlpha,loop.id,opacity);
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
void vaporCloud(float phase){
    if(!fx.budget.ready||cfg.Effects.SonicBoomFXAlpha<=0)return;
    V center=localFx(fx.sonic.origin);
    V axis=(localFx(fx.sonic.origin+fx.sonic.normal)-center).normal();
    float depth=(fx.sonic.origin-frame.cam).dot(frame.dir);
    float alpha=clamp(cfg.Effects.SonicBoomFXAlpha,0,1)*clamp(1+depth,0,1);
    float radius=(.32f+1.25f*phase)*clamp(cfg.Effects.SonicBoomFXSize,.05f,4);
    int live=0;
    for(int i=0;i<12;i++){
        V dir=radial(axis,i*(2*3.141593f/12));
        float wobble=sine(i*2.39f+phase*3);
        V at=center+dir*(radius*(1+.07f*wobble))+axis*(.12f*wobble);
        fx.halo[i].follow(at,particleRotation(dir),radius*(.47f+.06f*wobble),alpha*(fx.ring.id?.55f:.9f));
        if(fx.halo[i].emitter.id)++live;
    }
    if(live>fx.peakCloud)fx.peakCloud=live;
}
void clearWave(){
    for(auto& puff:fx.halo)puff.stop();
    fx.ring.stop();fx.echo.stop();fx.slowWave.stop();
    fx.sonic={};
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
    // Illuminate the player locally without tinting the screen.
    float flash=clamp(1-float(fabs(t-120))/60.f,0,1);
    int alpha=int(flash*clamp(cfg.Effects.FlashAlpha,0,100));
    if(alpha)call(DRAW_LIGHT_WITH_RANGE,frame.pos+up*.5f,230,245,255,4.5f,alpha*.10f);
}
void superboost(bool active,V axis,float speed){
    auto& e=cfg.Effects;
    if(speed<320.f||!flight.air)fx.wasSuper=false;
    if(active&&fx.sonic.live()&&fx.custom&&!fx.customFront&&!fx.attemptedRing){
        fx.customFront=true;
        fx.attemptedEcho=false;
    }
    bool passing=(fx.customFront||(!fx.loaded&&fx.budget.ready))&&fx.sonic.live();
    if(passing&&active&&speed>=343.f)fx.wasSuper=true;
    if(!active&&!passing){clearWave();return;}
    if(active&&!passing&&!fx.wasSuper&&speed>=343.f){
        clearWave();
        fx.customFront=fx.custom;fx.ringRetry={};
        fx.peakCloud=0;fx.gotRing=false;fx.status.set(2200);
        fx.sonic.set(frame.pos,axis,(3.2f+clamp(speed/modeSpeed(true),0,1))*clamp(e.SonicBoomFXSize,.1f,2),
                     Time(clamp(e.SuperBoostConeMs,0,1000)));
        fx.wasSuper=true;fx.attemptedRing=fx.attemptedEcho=fx.attemptedSlow=false;++fx.fronts;
        if(!audio(0,"sonic_boom_v2",cfg.Sound.EffectVolume))sound("sonic_boom");
        if(cfg.Flight.SonicCameraShake&&!fx.chase.id)shake(.2f);
    }
    Time age=now-fx.sonic.start;
    if(!fx.sonic.live()){for(auto& puff:fx.halo)puff.stop();fx.ring.stop();fx.echo.stop();fx.slowWave.stop();return;}
    flightPostFx(age);
    float phase=fx.sonic.phase();
    if(fx.customFront||(!fx.loaded&&fx.budget.ready)){
        // A world-fixed origin would fall behind the camera in a single frame.
        if(active&&speed>1)fx.sonic.normal=axis;
        V head=frame.eye-frame.pos;
        if(head.length()>2.f||head.length()<.05f)head=fx.sonic.normal*.65f;
        // Use the rendered camera after wall correction. Preserve the flight
        // direction in chase view and limit lateral travel in side views.
        float align=fx.sonic.normal.dot(frame.dir);
        V back=fx.sonic.normal+frame.dir*clamp(.65f-align,0,2);
        float distance=clamp((frame.pos-frame.cam).dot(frame.dir),0,25);
        float travel=(1.32f*distance+.6f)/clamp(back.dot(frame.dir),.65f,1);
        float sweep=phase*(.4f+.6f*phase);
        fx.sonic.origin=frame.pos+head*(1.f-sweep)-back*(travel*sweep);
    }else if(phase<.78f){
        if(speed>1)fx.sonic.normal=axis;
        fx.sonic.origin=frame.pos+fx.sonic.normal*(.48f-5.8f*phase*phase);
    }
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
    if((fx.customFront||(!fx.loaded&&fx.budget.ready))&&age>=Time(clamp(e.RingDelayMs,0,1000)))
        vaporCloud(phase);
}
}
