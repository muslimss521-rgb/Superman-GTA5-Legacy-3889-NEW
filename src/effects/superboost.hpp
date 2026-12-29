#pragma once
namespace BW::Fx {
// Both pressure bands detach at the sonic crossing, once per SuperBoost.
void pressureBand(V center,V axis,float radius,float width,float fade){
    V prev=radial(axis,0);
    for(int i=1;i<=24;i++){
        V next=radial(axis,i*15*rad);
        auto band=[&](float w,int opacity){
            mistQuad(center+prev*(radius-w),center+next*(radius-w),
                     center+next*(radius+w),center+prev*(radius+w),int(opacity*fade));
        };
        band(width,56);band(width*.52f,92);
        prev=next;
    }
}
void superboost(bool active,V axis,float speed){
    if(active&&!fx.wasSuper&&speed>=343.f){
        fx.sonic.set(frame.pos,axis,7+3*clamp(speed/modeSpeed(true),0,1),520);
        fx.wasSuper=true;++fx.fronts;
    }
    if(!active){fx.wasSuper=false;fx.sonic={};}
    if(!fx.sonic.live())return;
    float t=fx.sonic.phase();
    V normal=fx.sonic.normal;
    float radius=1.15f+fx.sonic.size*t*(2-t);
    pressureBand(fx.sonic.origin,normal,radius,.21f+.36f*t,1-t);
    pressureBand(fx.sonic.origin-normal*1.65f,normal,radius*.68f,.15f+.26f*t,.9f*(1-t));
    float duration=clamp(cfg.Effects.SuperBoostConeMs,0,380);
    float age=float(now-fx.sonic.start);
    if(!active||age>=duration||speed<1)return;
    float fade=sine(3.14159f*age/duration);
    V tip=frame.pos+axis*.35f,base=frame.pos-axis*(1.2f+.9f*fade);
    V a=base+radial(axis,0)*1.3f;
    for(int i=1;i<=16;i++){
        V b=base+radial(axis,i*22.5f*rad)*1.3f;
        int alpha=int(fade*(30+5*sine(i*3.7f)));
        call(drawPoly,tip,a,b,217,225,230,alpha);
        call(drawPoly,tip,b,a,217,225,230,alpha);
        a=b;
    }
}
}
