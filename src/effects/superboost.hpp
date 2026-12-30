#pragma once
namespace BW::Fx {
// Transport the transverse basis during turns, including vertical flight.
V frontRight(V axis,V previous){
    V side=previous-axis*previous.dot(axis);
    if(side.length()<.05f)side=radial(axis,0);
    return side.normal();
}
void stopMist(){
    for(auto& m:fx.mist)m.stop();
    for(auto& retry:fx.mistRetry)retry={};
}
V particleRotation(V axis){
    return {float(asin(clamp(axis.z,-1,1)))/rad-90.f,0,float(atan2(-axis.x,axis.y))/rad};
}
void condensation(bool air,bool active,V axis,float speed){
    auto& e=cfg.Effects;
    if(!air||!e.SuperBoost||e.ConeDensity<=0||!fx.budget.ready){
        stopMist();
        fx.condensation=0;fx.release={};fx.inSuper=false;return;
    }
    if(active&&speed>1){
        if(!fx.inSuper){
            fx.coneRight=frontRight(axis,frame.right);
            fx.drift={};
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
    }else{
        if(fx.inSuper){
            fx.release.set(frame.pos,fx.coneAxis,fx.condensation,
                           e.Brake?Time(clamp(e.BrakeFadeMs,0,500)):0);
            fx.inSuper=false;
        }
        if(!fx.release.live()){stopMist();fx.condensation=0;return;}
        float t=fx.release.phase();
        fx.condensation=fx.release.size*(1-t*t);
    }
    float spread=fx.release.live()?fx.release.phase():0;
    float density=clamp(e.ConeDensity,0,2)*fx.condensation;
    V forward=fx.coneAxis,right=fx.coneRight,vertical=cross(forward,right);
    V shoulder=vector(GET_PED_BONE_COORDS,frame.hero,24818,0.f,0.f,0.f);
    if((shoulder-frame.pos).length()>1.4f)shoulder=frame.pos+forward*.35f;
    float phase=float(now%6000)*.00104719755f;
    constexpr Text slots[]={"sideA","verticalA","sideB","verticalB"};
    for(int i=0;i<4;i++){
        float a=i*90*rad+.18f*sine(phase*3+i);
        float curl=sine(phase*5+i*2.1f);
        V outward=right*cosine(a)+vertical*sine(a);
        float depth=.12f+.12f*i+.08f*curl+.6f*spread;
        V p=shoulder+outward*(.31f+.24f*depth+.045f*curl)-forward*depth+fx.drift*depth;
        V rot=particleRotation((outward*.32f-forward).normal());
        float scale=(.26f+.17f*fx.condensation+.045f*curl)*(1+.45f*spread);
        auto& m=fx.mist[i];
        if(m.id&&!call(loopAlive,m.id))m.id=0;
        if(!m.id&&fx.inSuper&&fx.mistRetry[i].every(1200)){
            call(SELECT_PARTICLE,"core");
            m.id=call(loopAt,"ent_amb_steam",p,rot,scale,0,0,0,0);
            report("ent_amb_steam",m.id,slots[i]);
        }
        if(!m.id)continue;
        call(loopOffsets,m.id,p,rot);
        call(loopScale,m.id,scale);
        call(loopAlpha,m.id,clamp(density*(.19f+.045f*curl+.09f*fx.bend),0,.65f));
    }
}
void wave(Loop& loop,bool& attempted,Time age,float gain){
    float t=float(age)/fx.sonic.duration;
    float radius=.78f+fx.sonic.size*(.26f*t+.74f*t*t);
    float fade=gain*(1-t*t)*(1-t*t);
    V axis=fx.sonic.normal;
    bool echo=&loop==&fx.echo;
    V center=fx.sonic.origin-axis*(echo?.38f:0.f);
    if(fx.customFront){
        // Keep native particles small and align their local Z with velocity.
        if(echo&&!cfg.Effects.AirDistortion)return;
        float scale=(echo?.24f:.85f)*clamp(cfg.Effects.SonicBoomFXSize,.05f,4);
        V rotation=particleRotation(axis);
        if(!attempted&&fx.custom){
            attempted=true;
            Text name=echo?"air_distortion":"sonic_boom";
            call(SELECT_PARTICLE,pack);
            loop.id=call(loopAt,name,center,rotation,scale,0,0,0,0);
            report(name,loop.id,"wave");
        }
        if(loop.id&&call(loopAlive,loop.id)){
            call(loopOffsets,loop.id,center,rotation);
            call(loopAlpha,loop.id,fade*(echo?.28f:.86f));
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
void superboost(bool active,V axis,float speed){
    // Rearm below Mach 1 with hysteresis so noise cannot retrigger the pair.
    if(speed<320.f)fx.wasSuper=false;
    if(active&&!fx.wasSuper&&speed>=343.f){
        fx.ring.stop();fx.echo.stop();
        fx.customFront=fx.custom;
        fx.sonic.set(frame.pos,axis,(3.2f+clamp(speed/modeSpeed(true),0,1))*clamp(cfg.Effects.SonicBoomFXSize,.1f,2),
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
