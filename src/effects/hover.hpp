#pragma once
namespace BW::Fx {
void hover(){
    // Two faint, descending eddies. Surface wash below has an independent cooldown.
    for(int i=0;i<2;++i){
        float t=float((now+i*290)%580)/580.f;
        V a=frame.pos-up*(.55f+t*.8f)+frame.right*((i?1.f:-1.f)*(.14f+.26f*t));
        V b=a-up*.33f+frame.right*((i?1.f:-1.f)*.095f);
        V w=frame.right*(.035f+.055f*t);
        mistQuad(a-w,a+w,b+w*1.6f,b-w*1.6f,int(23*sine(t*3.141593f)));
    }
    if(fx.wash.busy()||fx.launch.pulse.live())return;
    float range=clamp(cfg.Effects.HoverRange,0,12);
    if(range<=0)return;
    Surface s=below(frame.pos,range+cfg.Landing.ContactHeight);
    fx.wash.set(250);
    if(!s.valid)return;
    float u=clamp(1-(frame.pos.z-s.at.z-cfg.Landing.ContactHeight)/range,0,1);
    float intensity=u*u;
    if(intensity<.035f)return;
    fx.wash.set(int(320-140*intensity));
    fx.azimuth=wrap(fx.azimuth+137.5f);
    V p=s.at+radial(s.normal,fx.azimuth*rad)*(.24f+.45f*intensity);
    dust(kind(s),p,intensity*(.46f+.09f*sine(fx.azimuth*rad)));
    if(s.water)fx.ripple.set(s.at,up,1.8f*intensity,310);
}
// Store surface samples in world space so the wake bends with the flight path.
constexpr Word waveHeight=0xF6829842C06AE524ULL;
void waterWake(V p,V side,float speed,float proximity){
    float u=clamp((speed-12)/330.f,0,1);
    float power=(.28f+.72f*u)*proximity;
    auto& points=fx.foam;
    int& count=fx.foamCount;
    if(count&&(now-points[0].time>140||points[0].side.dot(side)<.25f||
               (p-points[0].pos).length()>clamp(speed*dt*1.6f,25,120)))count=0;
    if(!count||(p-points[0].pos).length()>.65f){
        if(count<28)++count;
        for(int i=count-1;i>0;i--)points[i]=points[i-1];
        points[0]={p,side,power,now};
    }
    float length=6+speed*.13f;
    float distance=0;
    V previous=p;
    for(int i=0;i<count;i++){
        auto& sample=points[i];
        float age=float(now-sample.time);
        float next=distance+(sample.pos-previous).length();
        if(age>700||next>length){count=i;break;}
        if(next-distance>.01f){
            float fade=(1-age/700.f)*(1-next/length);
            float width=.11f+.55f*sample.power;
            for(int sign=-1;sign<=1;sign+=2){
                V a=previous+(i?points[i-1].side:side)*(sign*(.32f+distance*.16f));
                V b=sample.pos+sample.side*(sign*(.32f+next*.16f));
                V rim=sample.side*(sign*width)+up*(width*.52f);
                mistQuad(a,b,b+rim,a+rim,int(185*sample.power*fade));
                line(a,b,233,248,255,int(215*sample.power*fade));
            }
        }
        previous=sample.pos;distance=next;
    }
    // Keep a single emitter on the confirmed water surface.
    float scale=clamp(cfg.Effects.WaterSprayScale,0,3)*power;
    if(fx.custom&&scale>.025f){
        V rotation={0,0,float(atan2(side.y,side.x))/rad};
        auto& spray=fx.spray;
        if(spray.id&&!call(loopAlive,spray.id))spray.id=0;
        if(!spray.id&&fx.sprayRetry.every(600)){
            call(SELECT_PARTICLE,pack);
            spray.id=call(loopAt,"water_turbulance",p,rotation,scale,0,0,0,0);
            report("water_turbulance",spray.id,"surface");
        }
        if(spray.id){
            call(loopOffsets,spray.id,p,rotation);
            call(loopScale,spray.id,scale);
            return;
        }
    }else fx.spray.stop();
    if(fx.pass.every(int(115-53*u))){
        for(int sign=-1;sign<=1;sign+=2)
            dust(Kind::Water,p+side*(sign*(.32f+.6f*power)),power*1.65f);
    }
}
void lowPass(V velocity,bool dry){
    velocity.z=0;
    float speed=velocity.length(),z=0;
    float height=cfg.Landing.ContactHeight+3.5f+clamp((speed-310)*.007f,0,3);
    bool water=fx.waterKnown;
    if(water)z=frame.pos.z-fx.lastGap;
    float gap=frame.pos.z-z;
    if(water&&gap>=0&&gap<height){
        // Confirm an unobstructed path to the water. Unknown probe results
        // are not evidence of open water under a bridge or a moving vehicle.
        int ticket=call(PROBE,frame.pos,frame.pos-up*gap,19,frame.hero,7),hit=0,id=0;
        alignas(8) Slots point{},normal{};
        if(ticket&&call(_GET_RAYCAST_RESULT,ticket,&hit,&point,&normal,&id)==2&&
           (!hit||point.z<z)){
            V p={frame.pos.x,frame.pos.y,z+.055f};
            waterWake(p,cross(velocity.normal(),up),speed,clamp((height-gap)/3.5f,0,1));
            return;
        }
    }
    fx.foamCount=0;
    if(!dry||!fx.pass.every(95))return;
    Surface s=below(frame.pos-velocity.normal()*1.35f,height);
    if(s.valid&&!s.water)dust(kind(s),s.at,.44f*clamp((height-frame.pos.z+s.at.z)/3.5f,0,1));
}
}

namespace BW::Fx {
void crossing(bool active,bool jump){
    if(!active||jump){fx.waterKnown=fx.submerged=false;return;}
    float z=0;
    if(!call(waveHeight,frame.pos,&z)&&!call(waterHeight,frame.pos,&z)){
        fx.waterKnown=fx.submerged=false;return;
    }
    float gap=frame.pos.z-z;
    bool wet=gap<(fx.submerged?.18f:-.18f);
    if(fx.waterKnown&&wet!=fx.submerged&&fx.splash.every(190)){
        float travel=fx.lastGap-gap;
        float t=fabs(travel)>.001f?clamp(fx.lastGap/travel,0,1):1;
        V p=fx.lastPos+(frame.pos-fx.lastPos)*t;
        p.z=z+.06f;
        float scale=clamp(frame.actual.length()/180.f,.6f,2.2f);
        dust(Kind::Water,p,scale,true);
        for(int sign=-1;sign<=1;sign+=2)dust(Kind::Water,p+frame.right*(sign*.65f),scale*.7f);
        fx.ripple.set(p,up,scale*4,380);
    }
    fx.lastGap=gap;fx.waterKnown=true;fx.submerged=wet;
    if(wet){
        V axis=frame.actual.normal();
        for(int i=0;i<6;i++){
            float t=float((now+i*57)%340)/340.f;
            V p=frame.pos-axis*(.8f+2.6f*t)+up*(.4f*t*t)+frame.right*(.24f*sine(i*2.f+5*t));
            halo(p,.035f+.055f*t,184,225,249,int(118*(1-t)));
        }
    }
}
}
