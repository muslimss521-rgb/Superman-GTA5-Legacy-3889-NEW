#pragma once
namespace BW::Fx {
// All landing materials get a visible burst. Never reduce unknown surfaces
// to the faint background dust used by hover and low passes.
bool landingBurst(Kind k,V p,float scale){
    if(k==Kind::Water)return dust(k,p,scale,true);
    bool started=fx.budget.emit("ent_dst_dust",p,scale*(k==Kind::Soil?1.24f:1.f),true);
    if(k==Kind::Grass)fx.budget.emit("ent_amb_wind_grass_dir",p,scale*.65f,true);
    return started;
}
bool continuousGround(const Surface& s,V p,V normal){
    return s.valid&&!s.water&&s.object==fx.crackObject&&s.normal.dot(normal)>=.94f&&fabs(s.at.z-p.z)<=.065f;
}
// Build one spoke at a time. Stop at the first missing or unsupported segment.
void fractures(){
    auto& c=fx.cracks;
    if(!c.live())return;
    if(fx.crackObject&&(!exists(fx.crackObject)||(where(fx.crackObject)-fx.crackAnchor).length()>.04f)){
        c={};return;
    }
    if(fx.ray<6){
        int i=fx.ray++;
        V dir=radial(c.normal,i*1.0472f+.17f*sine(i)),side=cross(c.normal,dir);
        V p=c.origin;
        for(int j=1;j<=4;j++){
            V q=p+(dir*(.18f+.036f*sine(i+j))+side*(.08f*sine(13*i+4*j)))*c.size;
            Surface s=below(q+up*.16f,.34f);
            if(!continuousGround(s,q,c.normal))break;
            fx.pattern[fx.segments++]={p,s.at};
            p=s.at;
            if(j==2){
                V tip=p+(dir+side)*(.10f*c.size);
                Surface branch=below(tip+up*.16f,.34f);
                if(continuousGround(branch,tip,c.normal))
                    fx.pattern[fx.segments++]={p,branch.at};
            }
        }
    }
    int alpha=int(240*clamp((1-c.phase())*4,0,1));
    for(int i=0;i<fx.segments;i++){
        auto& seg=fx.pattern[i];
        V edge=cross(seg.b-seg.a,c.normal).normal()*.014f;
        line(seg.a,seg.b,24,20,19,alpha);
        line(seg.a+edge,seg.b+edge,34,29,26,alpha*3/4);
    }
}
void crackGround(const Surface& s,float power){
    if(!s.valid||s.water)return;
    if(s.object&&(vehicle(s.object)||!exists(s.object)||vector(GET_ENTITY_VELOCITY,s.object).length()>.05f))return;
    fx.crackObject=s.object;
    if(s.object)fx.crackAnchor=where(s.object);
    fx.ray=fx.segments=0;
    fx.cracks.set(s.at,s.normal,1.9f+2.6f*power,Time(clamp(cfg.Effects.CrackMs,0,15000)));
}
void hardLanding(const Surface& s,const ContactEvent& contact){
    auto& e=cfg.Effects;
    auto& a=fx.slam;
    a={};a.type=kind(s);
    float threshold=cfg.Landing.ShockwaveMinSpeed;
    float u=clamp((contact.speed-threshold)/clamp(e.LandingFullSpeed-threshold,1,10000),0,1);
    a.power=u*u*(3-2*u);
    float radius=3+(clamp(e.LandingVisualMaxRadius,3,30)-3)*a.power;
    V drift=contact.incoming-s.normal*contact.incoming.dot(s.normal);
    a.drift=drift.normal()*clamp(drift.length()*.006f,0,.5f);
    float scale=clamp(e.HardDustScale,0,3)*(.36f+.64f*a.power);
    bool started=landingBurst(a.type,s.at,scale);
    if(started){
        a.pulse.set(s.at,s.normal,radius,Time(clamp(e.LandingDustTailMs,0,5000)));
        if(s.water)fx.ripple.set(s.at,up,radius,580);
    }
    crackGround(s,a.power);
}
void aftermath(){
    auto& a=fx.slam;auto& pulse=a.pulse;
    if(!pulse.live())return;
    float ms=float(now-pulse.start);
    float strength=clamp(cfg.Effects.HardDustScale,0,3)*(.33f+.67f*a.power);
    // Tiny ballistic chips settle at the original contact, without objects or forces.
    if(ms>=60&&a.type!=Kind::Water&&a.type!=Kind::Metal){
        for(int i=0;i<8;i++){
            float t=(ms-60-i*12)*.001f;
            float vz=2.2f+.31f*i;
            if(t<0||t>2*vz/9.81f)continue;
            V d=radial(pulse.normal,i*2.4f)+a.drift;
            V p=pulse.origin+d*(t*(1+a.power))+pulse.normal*(t*(vz-4.905f*t));
            line(p,p+d*.035f,103,95,89,int(155*(1-pulse.phase())));
        }
    }
    if(ms>=60&&ms<180&&a.type==Kind::Road){
        int slot=1+int((ms-60)/30);
        if(slot>a.bits){
            a.bits=slot;
            for(int j=0;j<2;j++){
                V d=radial(pulse.normal,slot*2.4f+j*3.14159f)+a.drift;
                fx.budget.emit("ent_brk_concrete",pulse.origin+d*(.4f+ms*.004f),.31f*strength,true);
            }
        }
    }
    float end=clamp(cfg.Effects.LandingFrontMs,0,2000);
    if(ms<100||ms>=end)return;
    float t=(ms-100)/(end-100);
    int slot=1+int(t*12);
    if(slot<=a.clouds)return;
    a.clouds=slot;
    V d=radial(pulse.normal,slot*2.4f);
    float r=pulse.size*t*(2-t);
    V p=pulse.origin+d*r;
    Surface s=below(p+up*.52f,1.1f);
    if(!s.valid||s.water!=(a.type==Kind::Water))return;
    landingBurst(kind(s),s.at,strength*(1-t)*(1-t)*(1+d.dot(a.drift)));
}
}
