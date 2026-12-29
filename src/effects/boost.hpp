#pragma once
namespace BW::Fx {
float modeSpeed(bool super){
    float kmh=super?cfg.SuperBoost.SpeedKmh:cfg.Boost.SpeedKmh;
    if(kmh>0)return clamp(kmh,1,3600)/3.6f;
    return clamp((super?cfg.Flight.SupersonicSpeed*clamp(cfg.SuperBoost.SpeedScale,.1f,5):
                  cfg.Boost.Speed)*flight.speedScale(),1,2000);
}
void boost(V axis,float speed,bool super){
    constexpr int limbs[]={18905,57005,14201,52301};
    float fraction=clamp(speed/modeSpeed(super),0,1);
    float limit=clamp(super?cfg.Effects.SuperBoostTrailMax:cfg.Effects.BoostTrailMax,0,20);
    fx.tail=limit*(.4f+.6f*fraction)*fx.compression;
    for(int i=0;i<4;i++){
        auto& path=fx.trails[i];
        if(call(GET_PED_BONE_INDEX,frame.hero,limbs[i])<0){path={};continue;}
        V p=vector(GET_PED_BONE_COORDS,frame.hero,limbs[i],0.f,0.f,0.f);
        if(!path.count)path.add(p-axis*fx.tail);
        path.add(p);
        path.draw(fx.tail,fx.compression*(super?68:63),{},super?.115f:.082f);
    }
}
}
