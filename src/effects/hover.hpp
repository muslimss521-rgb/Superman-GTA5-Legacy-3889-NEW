#pragma once
namespace BW::Fx {
void hover(){
    wavefront(fx.ripple);
    if(!flight.air||!hovering(flight.current)||!fx.wash.every(220))return;
    float range=clamp(cfg.Effects.HoverRange,1.5f,12);
    Surface s=below(frame.pos,range);
    if(!s.valid)return;
    float scale=clamp(1-(frame.pos.z-s.at.z)/range,.1f,1);
    if(s.water){
        fx.ripple.set(s.at,up,2.4f*scale,430);
        fx.wash.set(430);
    }else if(s.match("grass")||s.match("grass_short")||s.match("grass_long")){
        spark("core","ent_amb_wind_grass_dir",s.at,scale);
        return;
    }
    dust(s,.65f*scale);
}
}
