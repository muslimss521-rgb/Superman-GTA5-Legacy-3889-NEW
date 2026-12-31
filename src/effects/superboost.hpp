#pragma once
namespace BW::Fx {
V particleRotation(V axis){
    return {float(asin(clamp(axis.z,-1,1)))/rad-90.f,0,float(atan2(-axis.x,axis.y))/rad};
}
void wave(Loop& loop,Timer& retry,float gain){
    bool echo=&loop!=&fx.ring;
    if(echo&&!cfg.Effects.AirDistortion)return;
    V axis=fx.sonic.normal;
    V center=fx.sonic.origin-axis*(echo?.38f:0.f);
    float depth=(center-frame.cam).dot(frame.dir);
    float range=clamp((frame.pos-frame.cam).dot(frame.dir),.5f,25.f);
    // Expand near the lens, even after camera collision shortens the chase distance.
    float x=clamp(1-depth/(.8f*range),0,1);
    float nearLens=x*x*(3-2*x);
    float scale=clamp(cfg.Effects.SonicBoomFXSize,.05f,4)*
        (echo?gain*(.40f+1.6f*nearLens):1.f+.8f*nearLens);
    V offset=localFx(center);
    V rotation=particleRotation((localFx(center+axis)-offset).normal());
    if(loop.id&&!call(loopAlive,loop.id)){loop.id=0;retry={};}
    if(!loop.id&&fx.custom&&!fx.packGrace.running&&depth>0&&retry.every(50)){
        Text name=!echo?"sonic_boom":&loop==&fx.echo?"air_distortion":"air_distortion_slower";
        call(SELECT_PARTICLE,pack);
        loop.id=call(loopEntity,name,frame.hero,offset,rotation,scale,0,0,0);
        report(name,loop.id,"wave");
    }
    if(!loop.id)return;
    call(loopOffsets,loop.id,offset,rotation);
    call(loopScale,loop.id,scale);
    if(!echo)fx.gotRing=true;
    float alpha=echo?gain*(.18f+.52f*nearLens):clamp(cfg.Effects.SonicBoomFXAlpha,0,1);
    call(loopAlpha,loop.id,alpha*clamp(1+depth,0,1));
}
void clearWave(){
    fx.ring.stop();fx.echo.stop();fx.slowWave.stop();
    fx.sonic={};
}
void superboost(bool active,V axis,float speed){
    auto& e=cfg.Effects;
    if(speed<320.f||!flight.air)fx.wasSuper=false;
    bool passing=fx.sonic.live();
    if(passing&&active&&speed>=343.f)fx.wasSuper=true;
    if(!active&&!passing){clearWave();return;}
    if(active&&!passing&&!fx.wasSuper&&speed>=343.f){
        clearWave();
        fx.ringRetry=fx.echoRetry=fx.slowRetry={};
        fx.gotRing=false;fx.status.set(2200);
        fx.sonic.set(frame.pos,axis,(3.2f+clamp(speed/modeSpeed(true),0,1))*clamp(e.SonicBoomFXSize,.1f,2),
                     Time(clamp(e.SuperBoostConeMs,0,1000)));
        fx.wasSuper=true;++fx.fronts;
        if(!audio(0,"sonic_boom_v2",cfg.Sound.EffectVolume))sound("sonic_boom");
        if(cfg.Flight.SonicCameraShake&&!fx.chase.id)shake(.2f);
    }
    Time age=now-fx.sonic.start;
    if(!fx.sonic.live()){fx.ring.stop();fx.echo.stop();fx.slowWave.stop();return;}
    float phase=fx.sonic.phase();
    {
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
    }
    auto layer=[&](Loop& loop,Timer& retry,int delay,float gain){
        Time start=Time(clamp(delay,0,1000));
        if(age>=start)wave(loop,retry,gain);
    };
    layer(fx.ring,fx.ringRetry,e.RingDelayMs,1);
    layer(fx.echo,fx.echoRetry,e.DistortionDelayMs,1);
    layer(fx.slowWave,fx.slowRetry,e.SecondRingDelayMs,.75f);
}
}
