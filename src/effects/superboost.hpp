#pragma once
namespace BW::Fx {
void pressureBand(V center,V axis,float radius,float fade){
    V prev=radial(axis,0);
    for(int i=1;i<=40;i++){
        float angle=i*9.f*rad;
        V next=radial(axis,angle)*(1+.007f*sine(9*angle));
        float w=.018f+.012f*radius;
        mistQuad(center+prev*(radius-w),center+next*(radius-w),
                 center+next*(radius+w),center+prev*(radius+w),int((91+23*cosine(7*angle))*fade));
        prev=next;
    }
}
void wave(Loop& loop,bool& attempted,Time age,float gain){
    float t=float(age)/fx.sonic.duration;
    float radius=.78f+fx.sonic.size*(.26f*t+.74f*t*t);
    float fade=gain*clamp((1-t)*1.5f,0,1);
    if(fx.loaded&&!attempted){
        attempted=true;
        call(SELECT_PARTICLE,vapor);
        loop.id=call(loopAt,"bw_pressure",fx.sonic.origin,V{},radius,0,0,0,0);
        if(!loop.id)logLine("bw_pressure failed to start");
    }
    if(loop.id&&call(loopAlive,loop.id)){
        call(loopOffsets,loop.id,fx.sonic.origin,V{});
        call(loopScale,loop.id,radius);
        call(loopAlpha,loop.id,fade);
    }else{
        loop.id=0;
        pressureBand(fx.sonic.origin,fx.sonic.normal,radius,fade);
    }
}
void superboost(bool active,V axis,float speed){
    if(active&&!fx.wasSuper&&speed>=343.f){
        fx.sonic.set(frame.pos,axis,5+2*clamp(speed/modeSpeed(true),0,1),
                     Time(clamp(cfg.Effects.SuperBoostConeMs,0,1000)));
        fx.wasSuper=true;fx.attemptedRing=fx.attemptedEcho=false;++fx.fronts;
    }
    if(!active){fx.wasSuper=false;fx.sonic={};}
    Time age=now-fx.sonic.start,delay=Time(clamp(cfg.Effects.SecondRingDelayMs,0,500));
    if(!fx.sonic.duration||age>=fx.sonic.duration+delay){
        fx.ring.stop();fx.echo.stop();fx.sonic.duration=0;return;
    }
    // A stationary front would pass behind the chase camera in one frame.
    if(speed>1)fx.sonic.normal=axis;
    fx.sonic.origin=frame.pos+fx.sonic.normal*(.65f-.85f*fx.sonic.phase());
    if(fx.sonic.live())wave(fx.ring,fx.attemptedRing,age,1);
    else fx.ring.stop();
    if(age>=delay)wave(fx.echo,fx.attemptedEcho,age-delay,.83f);
}
}
