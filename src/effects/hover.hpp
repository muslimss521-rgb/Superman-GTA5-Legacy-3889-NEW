#pragma once
namespace BW::Fx {
void hover(){
    if(fx.wash.busy()||fx.launch.pulse.live())return;
    float range=clamp(cfg.Effects.HoverRange,0,12);
    if(range<=0)return;
    Surface s=below(frame.pos,range+cfg.Landing.ContactHeight);
    fx.wash.set(250);
    if(!s.valid)return;
    float u=clamp(1-(frame.pos.z-s.at.z-cfg.Landing.ContactHeight)/range,0,1);
    float intensity=u*u;
    if(intensity<.035f)return;
    fx.wash.set(int(320-140*intensity));
    fx.azimuth=wrap(fx.azimuth+137.5f);
    V p=s.at+radial(s.normal,fx.azimuth*rad)*(.24f+.45f*intensity);
    dust(kind(s),p,intensity*(.46f+.09f*sine(fx.azimuth*rad)));
    if(s.water)fx.ripple.set(s.at,up,1.8f*intensity,310);
}
void lowPass(V velocity){
    velocity.z=0;
    if(velocity.length()<12||!fx.pass.every(95))return;
    V dir=velocity.normal(),side=cross(dir,up);
    float height=cfg.Landing.ContactHeight+3.5f;
    Surface s=below(frame.pos-dir*1.35f,height);
    if(!s.valid)return;
    float scale=.44f*clamp((height-frame.pos.z+s.at.z)/3.5f,0,1);
    if(s.water){
        for(int i=-1;i<=1;i+=2)dust(Kind::Water,s.at+side*(i*.68f),scale);
    }else dust(kind(s),s.at,scale);
}
}
