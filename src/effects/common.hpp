#pragma once
namespace BW::Fx {
constexpr Word materialResult=0x65287525D951F6BEULL, waterHeight=0x8EE6B53CE13A9794ULL;
struct Surface {
    V at,normal;
    unsigned material;
    bool valid,water;
    bool match(Text name)const{return material&&material==unsigned(call(GET_HASH_KEY,name));}
};
Surface below(V pos,float range){
    int ticket=call(PROBE,pos,pos-up*range,19,frame.hero,7),hit=0,object=0;
    Slots p{},n{};unsigned mat=0;
    int result=call(materialResult,ticket,&hit,&p,&n,&mat,&object);
    bool solid=result==2&&hit&&n.z>.45f;
    float z=0;
    if(call(waterHeight,pos,&z)&&pos.z>=z&&pos.z-z<=range&&(!solid||z>p.z))
        return {{pos.x,pos.y,z+.035f},up,0,true,true};
    if(!solid)return {};
    return {p.xyz()+n.xyz()*.025f,n.xyz(),mat,true,false};
}
struct Pulse {
    Time start,duration;
    V origin,normal;
    float size;
    void set(V p,V axis,float radius,Time ms){*this={now,ms,p,axis,radius};}
    bool live()const{return duration&&now-start<duration;}
    float phase()const{return float(now-start)/duration;}
};
struct Runtime {
    Pulse launch,slam,cracks,sonic,ripple,prints[6];
    Timer wash,step,shock,preload;
    int foot,wind;
    bool wasSuper;
} fx;
V radial(V axis,float a){
    V x=cross(axis,fabs(axis.z)>.95f?V{0,1,0}:up).normal();
    return x*cosine(a)+cross(axis,x)*sine(a);
}
void ring(V p,V axis,float radius,int opacity){
    V last=p+radial(axis,0)*radius;
    for(int i=1;i<=24;i++){
        V next=p+radial(axis,i*15*rad)*radius;
        line(last,next,200,231,255,opacity);last=next;
    }
}
void wavefront(const Pulse& event){
    if(!event.live())return;
    float t=event.phase();
    ring(event.origin,event.normal,event.size*t*(2-t),int(175*(1-t)));
}
void dust(const Surface& s,float scale){
    spark("core",s.water?"water_splash_ped_wade":"ent_dst_dust",s.at,scale);
}
void wind(int mode){
    if(fx.wind==mode)return;
    fx.wind=mode;
    if(!cfg.Sound.Enabled||!flight.air)return;
    float gain=mode?clamp(cfg.Effects.WindGain,1,4)*(mode==2?1.2f:1.f):1;
    int volume=int(clamp(cfg.Sound.MasterVolume*cfg.Sound.FlightVolume*gain,0,1)*1000);
    sprintf(command,"setaudio bw1 volume to %d",volume);
    mciSendStringA(command,nullptr,0,nullptr);
}
void reset(){wind(0);fx={};events={};}
}
