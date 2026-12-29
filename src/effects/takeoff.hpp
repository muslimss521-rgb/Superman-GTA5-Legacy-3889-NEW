#pragma once
namespace BW::Fx {
void takeoff(){
    if(events.launch){
        fx.launch={};
        Surface s=below(frame.pos,cfg.Landing.ContactHeight+.75f);
        if(!s.valid)return;
        Kind k=kind(s);
        if(!dust(k,s.at,.82f,true)||k==Kind::Metal||k==Kind::Unknown)return;
        fx.launch.type=k;
        fx.launch.pulse.set(s.at,s.normal,3.8f,380);
        if(s.water)fx.ripple.set(s.at,up,3.6f,480);
    }
    auto& a=fx.launch;
    if(!a.pulse.live())return;
    float t=a.pulse.phase();
    int slot=int(t*7);
    if(slot<=a.clouds)return;
    a.clouds=slot;
    V p=a.pulse.origin+radial(a.pulse.normal,slot*2.4f)*(a.pulse.size*t*(2-t));
    dust(a.type,p,.52f*(1-.7f*t),true);
}
}
