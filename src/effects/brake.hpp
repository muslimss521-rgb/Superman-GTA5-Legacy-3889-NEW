#pragma once
namespace BW::Fx {
void brake(bool moving,bool poweredNow,bool stopping,float speed){
    bool sudden=fx.speed>25&&fx.speed-speed>clamp(dt,.001f,.1f)*100;
    if(!moving||poweredNow){
        fx.braking=false;fx.brake={};
    }else if(!fx.braking&&fx.speed>4&&(stopping||fx.wasPowered||sudden)){
        fx.braking=true;++fx.stops;
        fx.brake.set(frame.pos,fx.axis,clamp(fx.speed*.018f,.6f,6),Time(clamp(cfg.Effects.BrakeFadeMs,0,500)));
    }
    if(!fx.brake.live()){
        if(!poweredNow)for(auto& path:fx.trails)path={};
        if(!stopping&&!sudden)fx.braking=false;
        return;
    }
    float t=fx.brake.phase(),fade=(1-t)*(1-t);
    auto& p=fx.brake;
    for(auto& path:fx.trails)path.draw(fx.tail,65*fade,p.normal*(p.size*t));
    for(int i=0;i<5;i++){
        V offset=radial(p.normal,i*72*rad)*(.25f+t*.47f);
        V start=p.origin+offset-p.normal*(p.size*(1-t));
        line(start,start+p.normal*(p.size*.75f),207,219,225,int(74*fade));
    }
}
}
