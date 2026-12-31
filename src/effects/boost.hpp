#pragma once
namespace BW::Fx {
float modeSpeed(bool super){
    float kmh=super?cfg.SuperBoost.SpeedKmh:cfg.Boost.SpeedKmh;
    if(kmh>0)return clamp(kmh,1,7200)/3.6f;
    return clamp((super?cfg.Flight.SupersonicSpeed*clamp(cfg.SuperBoost.SpeedScale,.1f,5):
                  cfg.Boost.Speed)*flight.speedScale(),1,2000);
}
void stopFeet();
void loadVapor(){
    bool custom=call(HAS_NAMED_PTFX_ASSET_LOADED,pack)!=0;
    if(!custom&&(!fx.requestedPack||fx.custom)){
        call(REQUEST_NAMED_PTFX_ASSET,pack);
        fx.requestedPack=true;
    }
    if(custom!=fx.custom){
        stopFeet();
        fx.spray.stop();
        fx.custom=custom;
        logLine(custom?"blackwhitefx loaded":"blackwhitefx lost, using fallback");
    }
    if(custom)return;
    bool ready=call(HAS_NAMED_PTFX_ASSET_LOADED,vapor)!=0;
    if(ready&&!fx.loaded)logLine("blackwhite_fx loaded");
    fx.loaded=ready;
    if(!ready&&fx.requests<4){
        call(REQUEST_NAMED_PTFX_ASSET,vapor);
        ++fx.requests;
    }else if(!ready&&fx.requests==4){
        logLine("blackwhitefx and blackwhite_fx unavailable, foot trails and pressure wave disabled");
        ++fx.requests;
    }
}
void stopFeet(){
    for(auto& foot:fx.feet)foot.stop();
    for(auto& retry:fx.retry)retry={};
}
float trailScale(float speed){
    const auto& e=cfg.Effects;
    float t=clamp(speed/clamp(e.AirTrailDynamicSizeMaxSpeed,1,2000),0,1);
    float multiplier=clamp(e.AirTrailDynamicSizeMultiplier,1,10);
    return clamp(e.AirTrailSize*(1+(multiplier-1)*t),.05f,10);
}
void fadeFeet(){
    if(!fx.feet[0].id&&!fx.feet[1].id)return;
    if(!fx.fading){fx.fadeStart=now;fx.fading=true;}
    float t=float(now-fx.fadeStart)/clamp(cfg.Effects.TrailFadeMs,1,1000);
    if(t>=1){stopFeet();return;}
    for(auto& foot:fx.feet)if(foot.id)call(loopAlpha,foot.id,clamp(fx.lastAlpha*(1-t),0,1));
}
void boost(float speed,bool super){
    constexpr int soles[]={14201,52301};
    float fraction=clamp(speed/modeSpeed(super),0,1);
    float size=super?cfg.Effects.SuperBoostTrailMax/14.f:cfg.Effects.BoostTrailMax/6.f;
    float density=clamp(cfg.Effects.TrailDensity,0,2);
    if(size<=0||!density){stopFeet();return;}
    if(!super&&cfg.Effects.BoostTrailAlpha<=0){fadeFeet();return;}
    fx.fading=false;
    float strength=density*fx.compression*(super?clamp(speed/500.f,0,1):
        clamp(cfg.Effects.BoostTrailAlpha,0,1)*clamp((fraction-.45f)/.55f,0,1));
    fx.lastAlpha=strength;
    float scale=clamp((fx.custom?trailScale(speed):1.f)*size,.05f,10);
    for(int i=0;i<2;i++){
        auto& foot=fx.feet[i];
        if(!fx.custom&&!fx.loaded)foot.stop();
        if(foot.id&&!call(loopAlive,foot.id))foot.id=0;
        if(!foot.id&&(fx.custom||fx.loaded)&&fx.retry[i].every(750)){
            int bone=int(call(GET_PED_BONE_INDEX,frame.hero,soles[i]));
            if(bone<0){logLine("Foot bone missing",i?"right":"left");continue;}
            Text name=fx.custom?"air_trail":"bw_condensation";
            call(SELECT_PARTICLE,fx.custom?pack:vapor);
            foot.id=call(loopBone,name,frame.hero,V{0,0,-.055f},V{},bone,scale,0,0,0);
            report(name,foot.id,i?"right":"left");
        }
        if(foot.id){
            call(loopAlpha,foot.id,clamp(strength,0,1));
            call(loopScale,foot.id,scale);
        }
    }
}
}
