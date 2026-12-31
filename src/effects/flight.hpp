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
}
