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
        if(!cfg.Effects.LowPass){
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
constexpr Word waveHeight=0xF6829842C06AE524ULL;
void waterWake(V p,V side,float speed,float proximity){
    float minimum=clamp(cfg.Effects.WaterMinSpeed,12,1999);
    float full=clamp(cfg.Effects.WaterFullSpeed,minimum+1,2000);
    float u=clamp((speed-minimum)/(full-minimum),0,1);
    float power=(.28f+.72f*u)*proximity;
    fx.wakePower=power;
    // Keep one wake source on the water even as the hero moves between frames.
    float scale=clamp(cfg.Effects.WaterSprayScale,0,3)*power;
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
    // Never spray through a deck or a vehicle. Use a short non-degenerate
    // ray even when the actor's origin is exactly on the wave.
    int ticket=call(PROBE,frame.pos+up*.035f,frame.pos-up*fx.lastGap,19,frame.hero,7),hit=0,id=0;
    alignas(8) Slots point{},normal{};
    if(!ticket||call(_GET_RAYCAST_RESULT,ticket,&hit,&point,&normal,&id)!=2||
       (hit&&point.z>=z))return false;
    V p={frame.pos.x,frame.pos.y,z+.055f};
    if(speed>=clamp(cfg.Effects.WaterMinSpeed,12,1999)){
        waterWake(p,cross(flat.normal(),up),speed,proximity);
    }else if(cfg.Effects.Hover&&cfg.Effects.WaterSprayScale>0&&fx.waterMist.every(200)){
        spark(pack,"bw_splash",p,.16f*proximity*clamp(cfg.Effects.WaterSprayScale,0,3));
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
    if(!active||jump){fx.waterKnown=fx.submerged=false;return;}
    float z=0;
    if(!call(waveHeight,frame.pos,&z)&&!call(waterHeight,frame.pos,&z)){
        fx.waterKnown=fx.submerged=false;return;
    }
    float gap=frame.pos.z-z;
    bool wet=gap<(fx.submerged?.18f:-.18f);
    if(fx.waterKnown&&wet!=fx.submerged&&fx.splash.every(190)){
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
