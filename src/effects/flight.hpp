#pragma once
namespace BW::Fx {
void flow(V axis,float speed){
    float angle=float(now%2000)*.003141593f;
    for(int i=0;i<5;i++){
        V r=radial(axis,angle+i*72*rad);
        V p=frame.pos+r*.43f+axis*.25f;
        V mid=p+r*.13f-axis*.7f;
        line(p,mid,222,239,255,75);
        line(mid,mid-axis*clamp(speed*.035f,.5f,4),205,230,255,42);
    }
}
}
