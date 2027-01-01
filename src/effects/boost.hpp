#pragma once
namespace BW::Fx {
float modeSpeed(bool super){
    float kmh=super?cfg.SuperBoost.SpeedKmh:cfg.Boost.SpeedKmh;
    if(kmh>0)return clamp(kmh,1,7200)/3.6f;
    return clamp((super?cfg.Flight.SupersonicSpeed*clamp(cfg.SuperBoost.SpeedScale,.1f,5):
                  cfg.Boost.Speed)*flight.speedScale(),1,2000);
}
void loadVapor(){
    bool custom=call(HAS_NAMED_PTFX_ASSET_LOADED,pack)!=0;
    if(!custom||!fx.requestedPack){
        call(REQUEST_NAMED_PTFX_ASSET,pack);
        fx.requestedPack=true;
    }
    if(!custom&&fx.custom){
        if(!fx.packGrace.running)fx.packGrace.set(250);
        if(fx.packGrace.busy())return;
        fx.spray.stop();
        logLine("blackwhitefx missing");
    }
    if(custom&&!fx.custom)logLine("blackwhitefx loaded");
    fx.custom=custom;
    fx.packGrace={};
}
void stopTrails(){
    fx.fading=false;fx.lastAlpha=0;fx.trailSpeed=fx.sonicSpeed=0;fx.trailAxis={};
    for(auto& trail:fx.trails)trail.stop();
    for(auto& retry:fx.retry)retry={};
}
float trailScale(float speed){
    const auto& e=cfg.Effects;
    float t=clamp(speed/clamp(e.AirTrailDynamicSizeMaxSpeed,1,2000),0,1);
    float multiplier=clamp(e.AirTrailDynamicSizeMultiplier,1,10);
    return clamp(e.AirTrailSize*(1+(multiplier-1)*t),.05f,10);
}
float limbAlpha(int i){
    const auto& e=cfg.Effects;
    const auto& src=trailSources[i];
    if(src.foot<0)return clamp(e.HandTrailAlpha,0,1);
    float alpha=src.inner?e.FootTrailInnerAlpha:e.FootTrailOuterAlpha;
    float t=flowAngle(),offset=src.foot*2.35f;
    float flow=.965f+.022f*sine(11*t+offset)+.013f*cosine(19*t-offset);
    return vapor()*flow*clamp(e.FootTrailAlpha,0,1)*clamp(alpha,0,1);
}
void fadeTrails(){
    bool live=fx.lastAlpha>0;
    for(auto& trail:fx.trails)if(trail.id)live=true;
    if(!live)return;
    if(!fx.fading){fx.fadeStart=now;fx.fading=true;}
    float t=float(now-fx.fadeStart)/clamp(cfg.Effects.TrailFadeMs,1,1000);
    if(t>=1){stopTrails();return;}
    for(int i=0;i<trailCount;i++){
        float alpha=fx.lastAlpha*limbAlpha(i)*(1-t);
        if(fx.trails[i].id)call(loopAlpha,fx.trails[i].id,alpha);
    }
}
void boost(float speed,bool super,V correction={}){
    float fraction=clamp(speed/modeSpeed(super),0,1);
    float size=super?cfg.Effects.SuperBoostTrailMax/14.f:cfg.Effects.BoostTrailMax/6.f;
    float density=clamp(cfg.Effects.TrailDensity,0,2);
    if(size<=0||!density){stopTrails();return;}
    if(!super&&cfg.Effects.BoostTrailAlpha<=0){fadeTrails();return;}
    fx.fading=false;
    float strength=density*clamp(cfg.Effects.AirTrailAlpha,0,1)*(super?1.f:
        clamp(cfg.Effects.BoostTrailAlpha,0,1)*clamp(fraction*1.5f,.35f,1));
    if(cfg.Effects.AirTrailAlpha<=0){stopTrails();return;}
    fx.lastAlpha=clamp(strength,0,1);
    float fullScale=clamp(trailScale(speed)*size,.05f,10);
    fx.trailSize=fullScale;
    // Both layers use the same local heel position. A missing layer retries
    // independently without stopping the other foot or its wider trail.
    // A native ribbon is a record of past positions. With a working
    // renderer, project the current body axis from both heels just once.
    bool drawLimbs=preferScreen()||(cfg.Effects.LegTrails&&screenAllowed()&&!senses.camera);
    for(int i=0;i<trailCount;i++){
        const auto& src=trailSources[i];
        auto& trail=fx.trails[i];
        float alpha=limbAlpha(i);
        if(alpha<=0||drawLimbs){trail.stop();fx.retry[i]={};continue;}
        float scale=src.inner?clamp(fullScale*clamp(cfg.Effects.FootTrailInnerScale,.1f,1),.05f,10):fullScale;
        if(src.foot<0)scale*=.68f;
        if(trail.id&&!call(loopAlive,trail.id)){
            if(cfg.Effects.DebugFx)logLine("Trail expired",src.label);
            trail.id=0;
            fx.retry[i]={};
            if(src.foot>=0)++fx.lostFeet[src.foot];
        }
        if(!trail.id&&fx.custom&&!fx.packGrace.running&&fx.retry[i].every(50)){
            Text name="bw_trail";
            int bone=int(call(GET_PED_BONE_INDEX,frame.hero,src.bone));
            if(bone<0){logLine("Trail bone missing",src.label);continue;}
            auto uniqueId=[&](int id){
                for(auto& other:fx.trails)if(other.id==id)return 0;
                return id;
            };
            auto attach=[&](Word native){
                call(SELECT_PARTICLE,pack);
                return uniqueId(call(native,name,frame.hero,src.foot>=0?V{0,0,-.055f}:V{},V{},bone,scale,0,0,0));
            };
            trail.world=false;
            if(cfg.Effects.AirTrailPedBone)trail.id=attach(loopPedBone);
            if(!trail.id)trail.id=attach(loopBone);
            // Without a Present callback, try the same YPT rule in world space.
            V heel{};
            if(!trail.id&&!screenAllowed()&&limbPoint(i,correction,heel)){
                call(SELECT_PARTICLE,pack);
                trail.id=uniqueId(call(loopAt,name,heel,V{},scale,0,0,0,0));
                trail.world=trail.id!=0;
            }
            if(trail.id||cfg.Effects.DebugFx||fx.logRetry.every(2500))
                report(name,trail.id,src.label);
            if(!trail.id)++fx.failedStarts;
            else call(loopColour,trail.id,1.f,1.f,1.f,0);
        }
        if(trail.id){
            if(trail.world){
                V heel{};
                if(!limbPoint(i,correction,heel)){trail.stop();continue;}
                call(loopOffsets,trail.id,heel,V{});
            }
            call(loopAlpha,trail.id,fx.lastAlpha*alpha);
            call(loopScale,trail.id,scale);
        }
    }
}
}
