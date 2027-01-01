#pragma once
namespace BW::Fx {
// One entity-local source. A sustained cloud follows the back even if
// SpeedAssist advances the hero several metres inside a single frame.
void condensation(bool active,bool sonic,V axis,float speed){
    auto& mist=fx.condensation;
    float alpha=clamp(cfg.Effects.CloudAlpha,0,1)*clamp((speed-30.f)/110.f,0,1);
    if(!active||!fx.custom||alpha<=0||axis.length()<.5f){
        mist.stop();fx.cloudRetry={};return;
    }
    V offset=localFx(frame.pos-axis*(sonic?.68f:.48f));
    float size=clamp(.65f+speed*.0011f,.65f,1.43f);
    if(mist.id&&!call(loopAlive,mist.id)){mist.id=0;fx.cloudRetry={};}
    if(!mist.id&&!fx.packGrace.running&&fx.cloudRetry.every(250)){
        call(SELECT_PARTICLE,pack);
        mist.id=call(loopEntity,"bw_cloud",frame.hero,offset,V{},size,0,0,0);
        report("bw_cloud",mist.id,"back");
    }
    if(!mist.id)return;
    call(loopOffsets,mist.id,offset,V{});
    call(loopAlpha,mist.id,alpha*(sonic?1.f:.7f));
    call(loopScale,mist.id,size);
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
