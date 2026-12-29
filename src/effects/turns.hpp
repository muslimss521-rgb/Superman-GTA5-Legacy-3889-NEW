#pragma once
namespace BW::Fx {
void turns(V axis,V side,float speed){
    V delta=axis-fx.axis;
    float rate=fx.axis.length()>.5f?delta.length()/clamp(dt,.001f,.1f):0;
    float target=clamp((rate-.12f)/2.8f,0,1);
    fx.bend+=(target-fx.bend)*filterGain(16);
    if(fx.bend<.04f){fx.outside={};return;}
    V outward=delta.length()>.0001f?delta.normal()*-1:side;
    V p=frame.pos+outward*(.42f+.18f*fx.bend);
    fx.outside.add(p);
    fx.outside.draw(clamp(speed*.05f,1,12),90*fx.bend);
    V end=p-axis*clamp(speed*.018f,.35f,4)+outward*(fx.bend*.35f);
    line(p,end,215,223,227,int(45*fx.bend));
}
}
