#pragma once
namespace BW::Fx {
// Integer harmonics wrap together. Neither speed nor FPS resets the flow.
float flowAngle(){return float(now%12000u)*(6.283185307f/12000.f);}
float vapor(){return clamp(cfg.Effects.VaporOpacity,0,1);}
float ringOpacity(float phase){
    return vapor()*clamp(cfg.Effects.SonicBoomFXAlpha,0,1)*(1-.18f*phase*phase);
}
// Share position and density between the native source and the screen pass.
// Reuse a single handle, including during small eddies behind the shoulders.
void condensation(bool active,bool sonic,V axis,float speed){
    auto& mist=fx.condensation;
    float alpha=vapor()*clamp(cfg.Effects.CloudAlpha,0,1)*clamp((speed-30.f)/110.f,0,1);
    fx.mistAlpha=0;
    if(!cfg.Effects.BoostBodyCloud||!active||alpha<=0||axis.length()<.5f){
        mist.stop();fx.cloudRetry={};return;
    }
    float t=flowAngle();
    float drift=.06f*sine(7*t)+.035f*cosine(13*t);
    fx.mistPoint=frame.pos-axis*((sonic?.68f:.48f)+drift);
    fx.mistSize=clamp(.65f+speed*.0011f,.65f,1.43f)*(1.f+.045f*sine(9*t)+.028f*sine(17*t));
    fx.mistAlpha=alpha*(sonic?1.f:.7f)*(.93f+.045f*cosine(8*t)+.025f*sine(19*t));
    if(!fx.custom||preferScreen()){mist.stop();fx.cloudRetry={};return;}
    V offset=localFx(fx.mistPoint);
    if(mist.id&&!call(loopAlive,mist.id)){mist.id=0;fx.cloudRetry={};}
    if(!mist.id&&!fx.packGrace.running&&fx.cloudRetry.every(250)){
        call(SELECT_PARTICLE,pack);
        mist.id=call(loopEntity,"bw_cloud",frame.hero,offset,V{},fx.mistSize,0,0,0);
        report("bw_cloud",mist.id,"back");
    }
    if(!mist.id)return;
    call(loopOffsets,mist.id,offset,V{});
    call(loopAlpha,mist.id,fx.mistAlpha);
    call(loopScale,mist.id,fx.mistSize);
}
V lateral(V axis){
    V side=cross(axis,up);
    if(side.length()<.15f){
        side=fx.side-axis*fx.side.dot(axis);
        if(side.length()<.1f)side=cross(axis,V{0,1,0});
    }
    side=side.normal();
    if(side.dot(fx.side)<0)side=side*(-1);
    return side;
}
}
