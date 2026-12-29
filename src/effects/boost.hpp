#pragma once
namespace BW::Fx {
void boost(V axis,float speed){
    constexpr int limbs[]={18905,57005,14201,52301};
    for(int bone:limbs){
        if(call(GET_PED_BONE_INDEX,frame.hero,bone)<0)continue;
        V p=vector(GET_PED_BONE_COORDS,frame.hero,bone,0.f,0.f,0.f);
        V tail=axis*clamp(speed*.042f,.5f,12);
        for(int i=0;i<4;i++)
            line(p-tail*(i*.25f),p-tail*((i+1)*.25f),214,238,255,145-i*34);
    }
}
}
