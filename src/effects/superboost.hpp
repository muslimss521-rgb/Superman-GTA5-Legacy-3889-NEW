#pragma once
namespace BW::Fx {
V particleRotation(V axis){
    return {float(asin(clamp(axis.z,-1,1)))/rad-90.f,0,float(atan2(-axis.x,axis.y))/rad};
}
void wave(Loop& loop,Runtime::WaveClock& clock,Time delay,Time duration){
    auto& pulse=fx.sonic;
    Time age=now-pulse.start;
    if(age<delay)return;
    Time elapsed=clock.started?now-clock.start:0;
    if(!duration||elapsed>=duration||(!clock.started&&age-delay>=duration)){
        loop.stop();
        return;
    }
    // Expand only the cloud. The two refraction layers retain their own scale.
    float phase=float(elapsed)/duration;
    V axis=pulse.normal;
    V head=frame.eye-frame.pos;
    if(head.length()>2.f||head.length()<.05f)head=axis*.65f;
    float align=axis.dot(frame.dir);
    V back=axis+frame.dir*clamp(.65f-align,0,2);
    float distance=clamp((frame.pos-frame.cam).dot(frame.dir),0,25);
    float travel=(1.32f*distance+.6f)/clamp(back.dot(frame.dir),.65f,1);
    float sweep=phase*(.4f+.6f*phase);
    V center=frame.pos+head*(1.f-sweep)-back*(travel*sweep);
    bool ring=&loop==&fx.ring;
    if(ring)pulse.origin=center;
    float depth=(center-frame.cam).dot(frame.dir);
    float scale=clamp(cfg.Effects.SonicBoomFXSize,.05f,4);
    if(ring){
        float t=clamp(sweep*travel*back.dot(frame.dir)/clamp(distance,.1f,25),0,1);
        float start=clamp(cfg.Effects.RingStartScale,.1f,4);
        float end=clamp(cfg.Effects.RingCameraScale,start,6);
        scale=clamp(scale*(start+(end-start)*t*t*(3-2*t)),.05f,8);
    }
    V offset=localFx(center);
    V rotation=particleRotation((localFx(center+axis)-offset).normal());
    if(loop.id&&!call(loopAlive,loop.id)){loop.id=0;clock.retry={};}
    if(!loop.id&&fx.custom&&!fx.packGrace.running&&depth>0&&clock.retry.every(50)){
        Text name=ring?"sonic_boom":&loop==&fx.echo?"air_distortion":"air_distortion_slower";
        call(SELECT_PARTICLE,pack);
        loop.id=call(loopEntity,name,frame.hero,offset,rotation,scale,0,0,0);
        report(name,loop.id,"wave");
        if(loop.id&&!clock.started){
            // A late frame or streaming delay must not shorten this layer.
            clock.started=true;clock.start=now;
            if(age+duration>pulse.duration)pulse.duration=age+duration;
        }
    }
    if(!loop.id)return;
    call(loopOffsets,loop.id,offset,rotation);
    if(ring){
        call(loopScale,loop.id,scale);
        call(loopAlpha,loop.id,clamp(cfg.Effects.SonicBoomFXAlpha,0,1)*clamp(1+depth,0,1));
    }
}
void clearWave(){
    fx.ring.stop();fx.echo.stop();fx.slowWave.stop();
    fx.sonic={};
    fx.ringClock=fx.echoClock=fx.slowClock={};
}
void superboost(bool active,V axis,float speed){
    auto& e=cfg.Effects;
    Time ringDelay=Time(clamp(e.RingDelayMs,0,1000)),ringMs=Time(clamp(e.SuperBoostConeMs,0,1000));
    Time fastDelay=Time(clamp(e.DistortionDelayMs,0,1000)),fastMs=Time(clamp(e.DistortionMs,0,2000));
    Time slowDelay=Time(clamp(e.SecondRingDelayMs,0,1000)),slowMs=Time(clamp(e.SlowDistortionMs,0,2000));
    if(speed<320.f||!flight.air)fx.wasSuper=false;
    bool passing=fx.sonic.live();
    if(passing&&active&&speed>=343.f)fx.wasSuper=true;
    if(!active&&!passing){clearWave();return;}
    if(active&&!passing&&!fx.wasSuper&&speed>=343.f){
        clearWave();
        fx.status.set(2200);
        Time window=ringMs?ringDelay+ringMs:0;
        if(e.AirDistortion&&fastMs&&fastDelay+fastMs>window)window=fastDelay+fastMs;
        if(e.AirDistortion&&slowMs&&slowDelay+slowMs>window)window=slowDelay+slowMs;
        fx.sonic.set(frame.pos,axis,e.SonicBoomFXSize,window);
        fx.wasSuper=true;++fx.fronts;
        if(!audio(0,"sonic_boom_v2",cfg.Sound.EffectVolume))sound("sonic_boom");
        if(cfg.Flight.SonicCameraShake&&!fx.chase.id)shake(.2f);
    }
    if(!fx.sonic.live()){fx.ring.stop();fx.echo.stop();fx.slowWave.stop();return;}
    if(active&&speed>1)fx.sonic.normal=axis;
    wave(fx.ring,fx.ringClock,ringDelay,ringMs);
    if(e.AirDistortion){
        wave(fx.echo,fx.echoClock,fastDelay,fastMs);
        wave(fx.slowWave,fx.slowClock,slowDelay,slowMs);
    }else{fx.echo.stop();fx.slowWave.stop();}
}
}
