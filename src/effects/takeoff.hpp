#pragma once
namespace BW::Fx {
void takeoff(){
    if(events.launch){
        Surface s=below(frame.pos,3);
        if(s.valid){
            dust(s,1.1f);
            if(!s.water)spark("core","ent_dst_rocks_small",s.at,.55f);
            fx.launch.set(s.at,s.normal,4,390);
        }
    }
    wavefront(fx.launch);
}
}
