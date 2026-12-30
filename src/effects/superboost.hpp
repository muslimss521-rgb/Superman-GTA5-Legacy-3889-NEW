#pragma once
namespace BW::Fx {
void pressureBand(V center,V axis,float radius,float fade){
    V prev=radial(axis,0);
    for(int i=1;i<=80;i++){
        float angle=i*4.5f*rad;
        V next=radial(axis,angle)*(1+.007f*sine(9*angle));
        float w=.018f+.012f*radius;
        mistQuad(center+prev*(radius-w),center+next*(radius-w),
                 center+next*(radius+w),center+prev*(radius+w),int((55+16*cosine(7*angle))*fade));
        prev=next;
    }
}
void superboost(bool active,V axis,float speed){
    if(active&&!fx.wasSuper&&speed>=343.f){
        fx.sonic.set(frame.pos,axis,7+3*clamp(speed/modeSpeed(true),0,1),
                     Time(clamp(cfg.Effects.SuperBoostConeMs,0,1000)));
        fx.wasSuper=true;fx.attemptedRing=false;++fx.fronts;
    }
    if(!active){fx.wasSuper=false;fx.sonic={};}
    if(!fx.sonic.live()){fx.ring.stop();return;}
    float t=fx.sonic.phase();
    if(now-fx.sonic.start<180&&speed>1){
        fx.sonic.origin=frame.pos+axis*(.65f-.85f*t);
        fx.sonic.normal=axis;
    }
    float radius=.95f+fx.sonic.size*t*t;
    float fade=(1-t)*(1-t);
    if(fx.loaded&&!fx.attemptedRing){
        fx.attemptedRing=true;
        call(SELECT_PARTICLE,vapor);
        fx.ring.id=call(loopAt,"bw_pressure",fx.sonic.origin,V{},radius,0,0,0,0);
        if(!fx.ring.id)logLine("bw_pressure failed to start");
    }
    if(fx.ring.id&&call(loopAlive,fx.ring.id)){
        call(loopOffsets,fx.ring.id,fx.sonic.origin,V{});
        call(loopScale,fx.ring.id,radius);
        call(loopAlpha,fx.ring.id,fade);
    }else{
        fx.ring.id=0;
        pressureBand(fx.sonic.origin,fx.sonic.normal,radius,fade);
    }
}
}
