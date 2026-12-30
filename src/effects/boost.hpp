#pragma once
namespace BW::Fx {
float modeSpeed(bool super){
    float kmh=super?cfg.SuperBoost.SpeedKmh:cfg.Boost.SpeedKmh;
    if(kmh>0)return clamp(kmh,1,3600)/3.6f;
    return clamp((super?cfg.Flight.SupersonicSpeed*clamp(cfg.SuperBoost.SpeedScale,.1f,5):
                  cfg.Boost.Speed)*flight.speedScale(),1,2000);
}
void loadVapor(){
    bool ready=call(HAS_NAMED_PTFX_ASSET_LOADED,vapor)!=0;
    if(ready&&!fx.loaded)logLine("blackwhite_fx loaded");
    fx.loaded=ready;
    if(!ready&&fx.requests<4){
        call(REQUEST_NAMED_PTFX_ASSET,vapor);
        ++fx.requests;
    }else if(!ready&&fx.requests==4){
        logLine("blackwhite_fx unavailable, using fallback");
        ++fx.requests;
    }
}
void stopFeet(){
    for(auto& foot:fx.feet)foot.stop();
    for(auto& retry:fx.retry)retry={};
}
void boost(V axis,float speed,bool super){
    constexpr int soles[]={14201,52301};
    float fraction=clamp(speed/modeSpeed(super),0,1);
    float limit=clamp(super?cfg.Effects.SuperBoostTrailMax:cfg.Effects.BoostTrailMax,0,20);
    fx.tail=limit*(.4f+.6f*fraction)*fx.compression;
    if(fx.tail<.01f){stopFeet();return;}
    float scale=clamp(.45f+.09f*fx.tail,.45f,1.55f);
    for(int i=0;i<2;i++){
        auto& foot=fx.feet[i];
        int bone=int(call(GET_PED_BONE_INDEX,frame.hero,soles[i]));
        if(bone<0){foot.stop();continue;}
        if(!fx.loaded)foot.stop();
        if(foot.id&&!call(loopAlive,foot.id))foot.id=0;
        if(!foot.id&&fx.loaded&&fx.retry[i].every(750)){
            call(SELECT_PARTICLE,vapor);
            foot.id=call(loopBone,"bw_condensation",frame.hero,V{0,0,-.055f},V{},bone,scale,0,0,0);
            if(!foot.id)logLine("bw_condensation failed to start");
        }
        if(foot.id){
            call(loopAlpha,foot.id,fx.compression*(.55f+.45f*fraction));
            call(loopScale,foot.id,scale);
            continue;
        }
        // Short detached filaments. Avoid quads crossing the chase camera.
        V p=vector(GET_PED_BONE_COORDS,frame.hero,soles[i],0.f,0.f,-.055f);
        for(int j=0;j<7;j++){
            float t=j/7.f;
            V a=p-axis*(fx.tail*t)+radial(axis,j*2.4f+float(now%4000)*.001571f)*(.018f+.085f*t);
            line(a,a-axis*(fx.tail*.12f),220,232,240,int(65*fx.compression*(1-t)));
        }
    }
}
}
