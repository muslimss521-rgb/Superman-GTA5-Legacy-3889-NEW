#pragma once
namespace BW::Fx {
constexpr Word drawPoly=0xAC26716048436851ULL;
void superboost(bool active,V axis){
    if(active){
        if(!fx.wasSuper||fx.shock.every(650)){
            fx.sonic.set(frame.pos,axis,fx.wasSuper?3.f:7.f,380);
            fx.shock.set(650);
        }
        // The cone follows the player. The pressure front stays at emission.
        V tip=frame.pos+axis*.4f,base=frame.pos-axis*1.9f;
        V a=base+radial(axis,0)*1.32f;
        for(int i=1;i<=16;i++){
            V b=base+radial(axis,i*22.5f*rad)*1.32f;
            call(drawPoly,tip,a,b,216,237,255,28);
            call(drawPoly,tip,b,a,216,237,255,28);
            a=b;
        }
        for(int i=0;i<4;i++){
            float t=(i+1)*.25f;
            ring(frame.pos-axis*(1.9f*t),axis,.22f+t*1.1f,105-i*22);
        }
    }
    fx.wasSuper=active;
    wavefront(fx.sonic);
}
}
