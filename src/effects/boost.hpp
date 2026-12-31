#pragma once
namespace BW::Fx {
float modeSpeed(bool super){
    float kmh=super?cfg.SuperBoost.SpeedKmh:cfg.Boost.SpeedKmh;
    if(kmh>0)return clamp(kmh,1,7200)/3.6f;
    return clamp((super?cfg.Flight.SupersonicSpeed*clamp(cfg.SuperBoost.SpeedScale,.1f,5):
                  cfg.Boost.Speed)*flight.speedScale(),1,2000);
}
void stopTrails();
void loadVapor(){
    bool custom=call(HAS_NAMED_PTFX_ASSET_LOADED,pack)!=0;
    if(!custom){
        call(REQUEST_NAMED_PTFX_ASSET,pack);
        fx.requestedPack=true;
    }
    if(custom!=fx.custom){
        stopTrails();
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
        logLine("blackwhitefx and blackwhite_fx unavailable, using core vapor only");
        ++fx.requests;
    }
}
void stopTrails(){
    fx.fading=false;fx.lastAlpha=0;fx.trailHold={};fx.trailSpeed=0;
    for(auto& jet:fx.jets)jet.stop();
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
    for(int i=0;i<4;i++)if(fx.trails[i].id||fx.jets[i].emitter.id)live=true;
    if(!live)return;
    if(!fx.fading){fx.fadeStart=now;fx.fading=true;}
    float t=float(now-fx.fadeStart)/clamp(cfg.Effects.TrailFadeMs,1,1000);
    if(t>=1){stopTrails();return;}
    for(int i=0;i<4;i++){
        float alpha=fx.lastAlpha*limbAlpha(i)*(1-t);
        if(fx.trails[i].id)call(loopAlpha,fx.trails[i].id,alpha);
        if(fx.jets[i].emitter.id)call(loopAlpha,fx.jets[i].emitter.id,alpha*(fx.trails[i].id?.5f:.95f));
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
    float scale=clamp((fx.custom?trailScale(speed):1.f)*size,.05f,10);
    // Keep a short independent vapor stream even when an air_trail handle
    // exists. A valid handle alone says nothing about pixels on screen.
    bool vaporOn=super&&fx.budget.ready;
    V rear=frame.actual.length()>1?frame.actual.normal()*-1.f:fx.axis*-1.f;
    V angle=vaporOn?particleRotation((localFx(frame.pos+rear)-localFx(frame.pos)).normal()):V{};
    for(int i=0;i<4;i++){
        if(vaporOn&&limbAlpha(i)>0){
            V point=vector(GET_PED_BONE_COORDS,frame.hero,bones[i],0.f,0.f,0.f);
            if((point-frame.pos).length()<3.f){
                float alpha=fx.lastAlpha*limbAlpha(i)*(fx.trails[i].id?.5f:.95f);
                fx.jets[i].follow(localFx(point+rear*.12f),angle,(.16f+.12f*fraction)*(i<2?1.f:.8f),alpha);
            }else fx.jets[i].stop();
        }else fx.jets[i].stop();
        auto& trail=fx.trails[i];
        if((!fx.custom&&(i>=2||!fx.loaded))||limbAlpha(i)<=0){trail.stop();continue;}
        if(trail.id&&!call(loopAlive,trail.id)){
            if(cfg.Effects.DebugFx)logLine("Trail expired",labels[i]);
            trail.id=0;
        }
        if(!trail.id&&(fx.custom||fx.loaded)&&fx.retry[i].every(50)){
            int bone=int(call(GET_PED_BONE_INDEX,frame.hero,bones[i]));
            if(bone<0){logLine("Trail bone missing",labels[i]);continue;}
            Text name=fx.custom?"air_trail":"bw_condensation";
            auto attach=[&](Word native){
                call(SELECT_PARTICLE,fx.custom?pack:vapor);
                return call(native,name,frame.hero,i<2?V{0,0,-.055f}:V{},V{},bone,scale,0,0,0);
            };
            bool ped=fx.custom&&cfg.Effects.AirTrailPedBone;
            if(ped)trail.id=attach(loopPedBone);
            if(!trail.id){
                if(ped&&cfg.Effects.DebugFx)logLine("Trail ped rejected, trying entity",labels[i]);
                trail.id=attach(loopBone);
            }
            report(name,trail.id,labels[i]);
            if(trail.id&&fx.custom)call(loopColour,trail.id,1.f,1.f,1.f,0);
        }
        if(trail.id){
            call(loopAlpha,trail.id,fx.lastAlpha*limbAlpha(i));
            call(loopScale,trail.id,scale);
        }
    }
}
}
