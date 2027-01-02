#pragma once
namespace BW::Fx {
// Shared by hovering, forward flight and both boosts. Zero outside the
// interval, but visibly nonzero at its inclusive upper bound.
float waterProximity(float gap){
    float limit=clamp(cfg.Effects.WaterMaxHeight,0,50);
    if(limit<=0||gap<0||gap>limit)return 0;
    float edge=clamp(cfg.Effects.WaterEdgeStrength,0,1);
    float t=1-gap/limit;
    return edge+(1-edge)*t*t*(3-2*t);
}
void hover(){
    if(fx.wash.busy()||fx.launch.pulse.live())return;
    float range=clamp(cfg.Effects.HoverRange,0,12);
    if(range<=0)return;
    Surface s=below(frame.pos,range+cfg.Landing.ContactHeight);
    fx.wash.set(250);
    if(!s.valid)return;
    // LowPass has already tested the actual wave and obstructions.
    if(s.water){
        if(!cfg.Effects.LowPass&&!Wake::current()){
            float wet=waterProximity(frame.pos.z-(s.at.z-.025f));
            if(wet>0)spark(pack,"bw_splash",s.at,.12f*wet);
        }
        return;
    }
    float u=clamp(1-(frame.pos.z-s.at.z-cfg.Landing.ContactHeight)/range,0,1);
    float intensity=u*u;
    if(intensity<.035f)return;
    fx.wash.set(int(320-140*intensity));
    fx.azimuth=wrap(fx.azimuth+137.5f);
    V p=s.at+radial(s.normal,fx.azimuth*rad)*(.24f+.45f*intensity);
    spark(pack,"bw_gust",p,.12f*intensity);
}
bool waveAt(V pos,float& z){
    return call(waveHeight,pos,&z)||call(waterHeight,pos,&z);
}
bool openWater(V pos,float z){
    // A bridge, pier or boat between the player and the wave blocks the wind.
    int ticket=call(PROBE,pos+up*.035f,V{pos.x,pos.y,z},19,frame.hero,7),hit=0,id=0;
    alignas(8) Slots point{},normal{};
    return ticket&&call(_GET_RAYCAST_RESULT,ticket,&hit,&point,&normal,&id)==2&&
           (!hit||point.z<z);
}
void waterPressure(float amplitude,float proximity){
    // Depress a narrow patch relative to the local unmodified water level.
    // Sample at most two extra points when a fast step skips the camera.
    float depth=clamp(cfg.Effects.WaterDepression,0,1);
    if(depth<=0||amplitude*proximity<=.025f)return;
    V delta=frame.pos-fx.lastPos;
    int samples=1;
    if(fx.hadWake&&delta.length()<55.f)samples=int(clamp(1+delta.length()/4.f,1,3));
    for(int i=0;i<samples;++i){
        V pos=frame.pos-delta*(float(i)/samples);
        float still=0;
        if(!call(waterHeight,pos,&still))continue;
        float local=proximity;
        if(i){
            float z=still;
            if(!call(waveHeight,pos,&z))z=still;
            local=waterProximity(pos.z-z);
            if(amplitude*local<=.025f||!openWater(pos,z))continue;
        }
        float force=clamp(amplitude*local,0,1.5f);
        // Height precedes radius (citizenfx/natives #535).
        call(modifyWater,pos.x,pos.y,still-depth*force,.65f+1.75f*force);
    }
}
void waterWake(V p,V side,float speed,float proximity){
    float minimum=clamp(cfg.Effects.WaterMinSpeed,12,1999);
    float full=clamp(cfg.Effects.WaterFullSpeed,minimum+1,2000);
    float u=clamp((speed-minimum)/(full-minimum),0,1);
    float flow=.28f+.72f*u;
    fx.wakePower=flow*proximity;
    // Keep one wake source on the water even as the hero moves between frames.
    float amplitude=clamp(cfg.Effects.WaterSprayScale,0,3)*flow;
    float scale=amplitude*proximity;
    waterPressure(amplitude,proximity);
    if(fx.custom&&scale>.025f){
        V rotation={0,0,float(atan2(side.y,side.x))/rad};
        auto& spray=fx.spray;
        if(spray.id&&!call(loopAlive,spray.id))spray.id=0;
        if(!spray.id&&fx.sprayRetry.every(600)){
            call(SELECT_PARTICLE,pack);
            spray.id=call(loopAt,"bw_wake",p,rotation,scale,0,0,0,0);
            report("bw_wake",spray.id,"surface");
        }
        if(spray.id){
            call(loopOffsets,spray.id,p,rotation);
            call(loopScale,spray.id,scale);
            call(loopAlpha,spray.id,.28f+.72f*proximity);
            return;
        }
        // Some installations reject loop handles while accepting bursts.
        if(fx.waterMist.every(140))spark(pack,"bw_splash",p,scale*.65f);
    }else fx.spray.stop();
}
bool waterPass(V flat,float speed){
    float proximity=fx.waterKnown?waterProximity(fx.lastGap):0;
    if(proximity<=0)return false;
    float z=frame.pos.z-fx.lastGap;
    if(!openWater(frame.pos,z))return false;
    V p={frame.pos.x,frame.pos.y,z+.055f};
    if(speed>=clamp(cfg.Effects.WaterMinSpeed,12,1999)){
        waterWake(p,cross(flat.normal(),up),speed,proximity);
    }else if(cfg.Effects.Hover&&cfg.Effects.WaterSprayScale>0&&fx.waterMist.every(int(290-150*proximity))){
        spark(pack,"bw_splash",p,.24f*proximity*clamp(cfg.Effects.WaterSprayScale,0,3));
    }
    return true;
}
void dryPass(V velocity,float speed){
    if(!fx.pass.every(95))return;
    float height=cfg.Landing.ContactHeight+3.5f+clamp((speed-310)*.007f,0,3);
    Surface s=below(frame.pos-velocity.normal()*1.35f,height);
    if(s.valid&&!s.water)spark(pack,"bw_gust",s.at,.12f*clamp((height-frame.pos.z+s.at.z)/3.5f,0,1));
}
}

namespace BW::Fx {
void crossing(bool active,bool jump){
    fx.waveValid=false;
    if(!active||jump){fx.waterKnown=fx.submerged=false;return;}
    float z=0;
    fx.waveValid=call(waveHeight,frame.pos,&z)&&std::isfinite(z);
    if(!fx.waveValid&&(!call(waterHeight,frame.pos,&z)||!std::isfinite(z))){
        fx.waterKnown=fx.submerged=false;return;
    }
    fx.waveZ=z;
    float gap=frame.pos.z-z;
    bool wet=gap<(fx.submerged?.18f:-.18f);
    if(fx.waterKnown&&wet!=fx.submerged&&!(wet&&fx.waterContact)&&fx.splash.every(190)){
        float travel=fx.lastGap-gap;
        float t=fabs(travel)>.001f?clamp(fx.lastGap/travel,0,1):1;
        V p=fx.lastPos+(frame.pos-fx.lastPos)*t;
        p.z=z+.06f;
        float scale=clamp(frame.actual.length()/180.f,.6f,2.2f);
        spark(pack,"bw_splash",p,scale);
    }
    fx.lastGap=gap;fx.waterKnown=true;fx.submerged=wet;
}
}
