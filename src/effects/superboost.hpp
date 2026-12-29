#pragma once
namespace BW::Fx {
constexpr Word drawPoly=0xAC26716048436851ULL;
void superboost(bool active,V axis,float speed){
    if(active&&!fx.wasSuper&&speed>1){
        fx.sonic.set(frame.pos,axis,5+3*clamp(speed/modeSpeed(true),0,1),410);
        fx.wasSuper=true;++fx.fronts;
    }
    if(!active)fx.wasSuper=false;
    if(!fx.sonic.live())return;
    float t=fx.sonic.phase();
    arc(fx.sonic.origin,fx.sonic.normal,fx.sonic.size*t*(2-t),int(56*(1-t)*(1-t)));
    float duration=clamp(cfg.Effects.SuperBoostConeMs,0,380);
    float age=float(now-fx.sonic.start);
    if(!active||age>=duration||speed<1)return;
    float fade=sine(3.14159f*age/duration);
    V tip=frame.pos+axis*.35f,base=frame.pos-axis*(1.2f+.9f*fade);
    V a=base+radial(axis,0)*1.3f;
    for(int i=1;i<=16;i++){
        V b=base+radial(axis,i*22.5f*rad)*1.3f;
        int alpha=int(fade*(19+4*sine(i*3.7f)));
        call(drawPoly,tip,a,b,217,225,230,alpha);
        call(drawPoly,tip,b,a,217,225,230,alpha);
        a=b;
    }
}
}
