#pragma once
namespace BW::Fx {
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
void flow(V axis,V side,float speed){
    float opacity=clamp((speed-4)/35,0,1);
    if(opacity<=0)return;
    V vertical=cross(side,axis);
    float length=clamp(speed*.025f,.4f,2);
    for(int i=-1;i<=1;i+=2){
        V p=frame.pos+side*(i*.29f)+vertical*.34f;
        V mid=p+side*(i*.095f)-axis*(length*.35f);
        line(p,mid,222,228,231,int(56*opacity));
        line(mid,p-axis*length,205,216,221,int(27*opacity));
    }
}
}
