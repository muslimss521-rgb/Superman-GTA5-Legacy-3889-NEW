#pragma once
namespace BW::Fx {
void takeoff(){
    if(events.launch){
        fx.launch={};
        Surface s=below(frame.pos,cfg.Landing.ContactHeight+.75f);
        if(!s.valid)return;
        Kind k=kind(s);
        if(!spark(pack,s.water?"water_rev":"thunderclap_dust",s.at,.45f)||k==Kind::Metal||k==Kind::Unknown)return;
        fx.launch.type=k;
        fx.launch.pulse.set(s.at,s.normal,3.8f,380);
    }

}
}
