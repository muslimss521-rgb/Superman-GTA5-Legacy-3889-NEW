#pragma once
namespace BW::Fx {
void turns(V axis){
    V delta=axis-fx.axis;
    float rate=fx.axis.length()>.5f?delta.length()/clamp(dt,.001f,.1f):0;
    float target=clamp((rate-.12f)/2.8f,0,1);
    fx.bend+=(target-fx.bend)*filterGain(16);

}
}
