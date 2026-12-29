#pragma once
namespace BW::Fx {
void sprint(){
    if(events.running){
        for(float side=-1;side<=1;side+=2){
            V p=frame.pos+cross(events.along,up)*(.27f*side);
            line(p,p-events.along*2.7f,211,235,255,90);
        }
        if(fx.step.every(115)){
            V foot=vector(GET_PED_BONE_COORDS,frame.hero,(fx.foot%2)?52301:14201,0.f,0.f,0.f);
            Surface s=below(foot+up*.45f,1.2f);
            if(s.valid){
                fx.budget.emit(s.water?"ped_foot_water":"ped_foot_dusty",s.at,.75f);
                V along=(events.along-s.normal*events.along.dot(s.normal)).normal();
                if(!s.water)fx.prints[fx.foot].set(s.at,along,.12f,630);
            }
            fx.foot=(fx.foot+1)%6;
        }
    }
    for(auto& step:fx.prints)if(step.live()){
        V d=step.normal*step.size;
        for(int i=-1;i<=1;i++){
            V p=step.origin+cross(d,up)*(.22f*i);
            line(p-d,p+d,69,57,43,int(170*(1-step.phase())));
        }
    }
}
}
