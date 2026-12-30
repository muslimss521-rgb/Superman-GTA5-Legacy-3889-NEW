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
    if(!fx.brake.live()&&!stopping&&!sudden)fx.braking=false;
}
}
