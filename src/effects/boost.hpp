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
    if(!custom){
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
    fx.fading=false;fx.lastAlpha=0;fx.trailSpeed=0;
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
    return clamp(i<2?cfg.Effects.FootTrailAlpha:cfg.Effects.HandTrailAlpha,0,1);
}
void fadeTrails(){
    bool live=false;
    for(int i=0;i<4;i++)if(fx.trails[i].id)live=true;
    if(!live)return;
    if(!fx.fading){fx.fadeStart=now;fx.fading=true;}
    float t=float(now-fx.fadeStart)/clamp(cfg.Effects.TrailFadeMs,1,1000);
    if(t>=1){stopTrails();return;}
    for(int i=0;i<4;i++){
        float alpha=fx.lastAlpha*limbAlpha(i)*(1-t);
        if(fx.trails[i].id)call(loopAlpha,fx.trails[i].id,alpha);
    }
}
V particleRotation(V axis);
void boost(float speed,bool super){
    constexpr int bones[]={14201,52301,18905,57005};
    constexpr Text labels[]={"left foot","right foot","left hand","right hand"};
    float fraction=clamp(speed/modeSpeed(super),0,1);
    float size=super?cfg.Effects.SuperBoostTrailMax/14.f:cfg.Effects.BoostTrailMax/6.f;
    float density=clamp(cfg.Effects.TrailDensity,0,2);
    if(size<=0||!density){stopTrails();return;}
    if(!super&&cfg.Effects.BoostTrailAlpha<=0){fadeTrails();return;}
    fx.fading=false;
    float strength=density*clamp(cfg.Effects.AirTrailAlpha,0,1)*(super?1.f:
        clamp(cfg.Effects.BoostTrailAlpha,0,1)*clamp((fraction-.45f)/.55f,0,1));
    if(cfg.Effects.AirTrailAlpha<=0){stopTrails();return;}
    fx.lastAlpha=clamp(strength,0,1);
    float scale=clamp(trailScale(speed)*size,.05f,10);
    // A valid bone handle can still produce no visible trail. Track each
    // animated ankle in player space, keeping the emitter axis along the wake.
    V rear=frame.actual.length()>1?frame.actual.normal()*-1.f:fx.axis*-1.f;
    V rotation=particleRotation((localFx(frame.pos+rear)-localFx(frame.pos)).normal());
    for(int i=0;i<4;i++){
        auto& trail=fx.trails[i];
        if(limbAlpha(i)<=0){trail.stop();continue;}
        if(trail.id&&!call(loopAlive,trail.id)){
            if(cfg.Effects.DebugFx)logLine("Trail expired",labels[i]);
            trail.id=0;
            fx.retry[i]={};
            if(i<2)++fx.lostFeet[i];
        }
        V offset{};
        bool foot=i<2;
        bool valid=false;
        if(foot){
            V point=vector(GET_PED_BONE_COORDS,frame.hero,bones[i],0.f,0.f,0.f);
            float reach=(point-frame.pos).length();
            valid=reach>.05f&&reach<2.5f;
            if(valid)offset=localFx(point+rear*.10f);
        }
        if(!trail.id&&fx.custom&&!fx.packGrace.running&&fx.retry[i].every(50)){
            Text name="air_trail";
            if(foot){
                if(valid&&cfg.Effects.AirTrailPedBone){
                    call(SELECT_PARTICLE,pack);
                    trail.id=call(loopEntity,name,frame.hero,offset,rotation,1.f,0,0,0);
                }
                fx.trackedFeet[i]=trail.id!=0;
            }
            if(!trail.id){
                int bone=int(call(GET_PED_BONE_INDEX,frame.hero,bones[i]));
                if(bone<0){logLine("Trail bone missing",labels[i]);continue;}
                auto attach=[&](Word native){
                    call(SELECT_PARTICLE,pack);
                    return call(native,name,frame.hero,foot?V{0,0,-.055f}:V{},V{},bone,1.f,0,0,0);
                };
                if(cfg.Effects.AirTrailPedBone)trail.id=attach(loopPedBone);
                if(!trail.id)trail.id=attach(loopBone);
            }
            report(name,trail.id,labels[i]);
            if(!trail.id)++fx.failedStarts;
            else call(loopColour,trail.id,1.f,1.f,1.f,0);
        }
        if(trail.id){
            if(foot&&valid&&fx.trackedFeet[i])call(loopOffsets,trail.id,offset,rotation);
            call(loopAlpha,trail.id,fx.lastAlpha*limbAlpha(i));
            call(loopScale,trail.id,scale);
        }
    }
}
}
