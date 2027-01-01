#pragma once
namespace BW::Fx {
V particleRotation(V axis){
    return {float(asin(clamp(axis.z,-1,1)))/rad-90.f,0,float(atan2(-axis.x,axis.y))/rad};
}
void clearWave(){
    fx.ring.stop();fx.echo.stop();fx.slowWave.stop();
    fx.sonic={};fx.waveClock={};
}
void wave(Time delay,Time ringMs,Time fastMs,Time slowMs){
    auto& pulse=fx.sonic;
    auto& clock=fx.waveClock;
    const auto& e=cfg.Effects;
    Time age=now-pulse.start;
    if(age<delay||(!ringMs&&!fastMs&&!slowMs))return;
    // A failed GTA particle start must never suppress either lens or
    // restart the wave. Age all three even when the dictionary streams late.
    if(!clock.started){clock.started=true;clock.start=pulse.start+delay;}
    Time elapsed=now-clock.start;

    // One trajectory for the cloud and both refraction layers. Follow the
    // flight axis at first, then converge on the live camera even in a turn.
    float phase=clamp(float(elapsed)/float(ringMs?ringMs:350),0,1);
    float sweep=phase*(.4f+.6f*phase);
    V axis=pulse.normal,head=frame.eye-frame.pos;
    if(head.length()>2.f||head.length()<.05f)head=axis*.65f;
    V back=axis+frame.dir*clamp(.65f-axis.dot(frame.dir),0,2);
    float distance=clamp((frame.pos-frame.cam).dot(frame.dir),0,25);
    float travel=(1.32f*distance+.6f)/clamp(back.dot(frame.dir),.65f,1);
    V center=frame.pos+head*(1.f-sweep)-back*(travel*sweep);
    float depth=(center-frame.cam).dot(frame.dir);
    float t=clamp(sweep*travel*back.dot(frame.dir)/clamp(distance,.1f,25),0,1);
    float blend=t*t*(3-2*t);
    // A distant or stale camera sample must not drag the wave off the player.
    float follow=clamp((25.f-(frame.cam-frame.pos).length())/12.f,0,1);
    center=center+(frame.cam+frame.dir*depth-center)*(blend*follow);
    pulse.origin=center;
    V offset=localFx(center);
    V rotation=particleRotation((localFx(center+axis)-offset).normal());

    // Retry only the failed source. Recovery cannot reset the shared clock
    // or produce a second pulse behind the camera.
    auto layer=[&](FlightLoop& loop,Timer& retry,Text name,Time duration,float scale){
        if(elapsed>=duration||preferScreen()){loop.stop();return;}
        if(loop.id&&!call(loopAlive,loop.id)){loop.id=0;retry={};}
        if(!loop.id&&fx.custom&&!fx.packGrace.running&&depth>0&&retry.every(50)){
            call(SELECT_PARTICLE,pack);
            loop.id=call(loopEntity,name,frame.hero,offset,rotation,scale,0,0,0);
            loop.world=false;
            if(!loop.id&&!screenAllowed()){
                call(SELECT_PARTICLE,pack);
                loop.id=call(loopAt,name,center,particleRotation(axis),scale,0,0,0,0);
                loop.world=loop.id!=0;
            }
            report(name,loop.id,"wave");
        }
        if(!loop.id)return;
        if(loop.world)call(loopOffsets,loop.id,center,particleRotation(axis));
        else call(loopOffsets,loop.id,offset,rotation);
        call(loopScale,loop.id,scale);
    };
    float base=clamp(e.SonicBoomFXSize,.05f,4);
    float start=clamp(e.RingStartScale,.1f,4);
    float end=clamp(e.RingCameraScale,start,6);
    // GTA can accept a YPT handle and still cull its refractive sprite.
    // Choose the refraction path independently of the ring style.
    bool screen=screenAllowed()&&!senses.camera;
    bool cloud=e.CloudRing&&screen;
    layer(fx.ring,clock.ringRetry,"bw_ring",cloud?0:ringMs,clamp(base*(start+(end-start)*blend),.05f,8));
    if(fx.ring.id)call(loopAlpha,fx.ring.id,ringOpacity(phase)*clamp(1+depth,0,1));
    if(screen||(!fastMs&&!slowMs)){fx.echo.stop();fx.slowWave.stop();return;}

    // Preserve apparent width when the speed camera opens beyond 55 degrees.
    float fov=fx.chase.id?fx.chase.view:real(GET_GAMEPLAY_CAM_FOV);
    float wide=float(tan(clamp(fov,55,85)*rad*.5f)/tan(55.f*rad*.5f));
    float nearHero=clamp(e.DistortionStartScale,.1f,4);
    float nearCamera=clamp(e.DistortionCameraScale,.1f,4)*wide;
    float scale=clamp(base*(nearHero+(nearCamera-nearHero)*blend),.05f,8);
    layer(fx.echo,clock.fastRetry,"bw_lens_fast",fastMs,scale);
    layer(fx.slowWave,clock.slowRetry,"bw_lens_slow",slowMs,scale);
}
void superboost(bool active,V axis,float speed){
    const auto& e=cfg.Effects;
    Time delay=Time(clamp(e.RingDelayMs,0,1000)),ringMs=Time(clamp(e.SuperBoostConeMs,0,1000));
    Time fastMs=e.AirDistortion?Time(clamp(e.DistortionMs,0,2000)):0;
    Time slowMs=e.AirDistortion?Time(clamp(e.SlowDistortionMs,0,2000)):0;
    if(speed<320.f||!flight.air)fx.wasSuper=false;
    bool passing=fx.sonic.live();
    if(passing&&active&&speed>=343.f)fx.wasSuper=true;
    if(!active&&!passing){clearWave();return;}
    if(active&&(events.repeatSonic||(!passing&&!fx.wasSuper&&speed>=343.f))){
        clearWave();
        fx.status.set(2200);
        Time longest=ringMs;
        if(fastMs>longest)longest=fastMs;
        if(slowMs>longest)longest=slowMs;
        fx.sonic.set(frame.pos,axis,e.SonicBoomFXSize,longest?delay+longest:0);
        fx.wasSuper=true;++fx.fronts;
        if(!audio(0,"sonic_boom_v2",cfg.Sound.EffectVolume))sound("sonic_boom");
        if(cfg.Flight.SonicCameraShake&&!fx.chase.id)shake(.2f);
    }
    if(!fx.sonic.live()){fx.ring.stop();fx.echo.stop();fx.slowWave.stop();return;}
    if(active&&speed>1)fx.sonic.normal=axis;
    wave(delay,ringMs,fastMs,slowMs);
}
}
