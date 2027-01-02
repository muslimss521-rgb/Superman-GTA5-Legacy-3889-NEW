#pragma once
namespace BW::Fx {
// Keep a short world-space dust cloud even if the native rejects the burst.
// Two translucent layers soften each puff. The contact stays fixed as the camera moves.
void startCloud(const Surface& s,bool soft,float power){
    if(s.water)return;
    auto& e=cfg.Effects;
    float scale=soft?clamp(e.SoftDustScale,0,.35f):clamp(e.HardDustScale,0,3);
    if(scale<=0)return;
    float radius=soft?scale*3.f:(1.5f+power*1.6f)*scale;
    fx.cloud.set(s.at,s.normal,radius,soft?490:Time(clamp(e.LandingDustTailMs,0,2000)));
    logLine("Landing dust fallback",soft?"soft":"impact");
}
void drawCloud(){
    const auto& c=fx.cloud;
    if(!c.live())return;
    float t=c.phase(),fade=(1-t)*(1-t);
    V right=frame.right,vertical=cross(right,(c.origin-frame.cam).normal()).normal();
    if(vertical.length()<.5f)vertical=up;
    for(int i=0;i<11;i++){
        V dir=radial(c.normal,i*2.4f);
        float r=c.size*(.18f+.055f*sine(i*7.f))*(.55f+t*1.8f);
        V p=c.origin+dir*(c.size*(.17f+t*(1.8f-t)*(.72f+.21f*cosine(i*5.f))))
            +c.normal*(r*(.52f+t));
        for(int layer=0;layer<2;layer++){
            V x=right*(r*(layer?.83f:1.28f)),y=vertical*(r*(layer?.58f:.91f));
            V a=p+x;
            for(int j=1;j<=8;j++){
                float angle=j*.78539816f;
                V b=p+x*cosine(angle)+y*sine(angle);
                int alpha=int((layer?68:34)*fade);
                call(drawPoly,p,a,b,188,171,145,alpha);
                call(drawPoly,p,b,a,188,171,145,alpha);
                a=b;
            }
        }
    }
}
// All landing materials get a visible burst. Never reduce unknown surfaces
// to the faint background dust used by hover and low passes.
bool landingBurst(Kind k,V p,float scale){
    if(fx.custom){
        Text name=k==Kind::Water?"bw_splash":"bw_dust";
        return fx.budget.emit(name,p,scale*(k==Kind::Soil?1.18f:1.f),true,pack);
    }
    if(k==Kind::Water)return dust(k,p,scale,true);
    bool started=fx.budget.emit("ent_dst_dust",p,scale*(k==Kind::Soil?1.24f:1.f),true);
    if(k==Kind::Grass)fx.budget.emit("ent_amb_wind_grass_dir",p,scale*.65f,true);
    return started;
}
void crackBurst(V point,float scale){
    if(!fx.custom)return; // The surface mark is independent of particle streaming.
    fx.budget.emit("bw_crack",point,scale,true,pack);
}
// A punch samples the lower hand at the clip's impact time. Probe from
// above the wrist in case the animation has already moved it below the floor.
Surface punchContact(){
    V hand{};
    bool found=false;
    const int hands[]={57005,18905};
    for(int bone:hands){
        if(call(GET_PED_BONE_INDEX,frame.hero,bone)<0)continue;
        V at=vector(GET_PED_BONE_COORDS,frame.hero,bone,0.f,0.f,0.f);
        if((at-frame.pos).length()>2.f)continue;
        if(!found||at.z<hand.z){hand=at;found=true;}
    }
    if(!found)return {};
    V origin={hand.x,hand.y,frame.pos.z+.25f};
    float range=cfg.Landing.ContactHeight+.6f;
    return below(origin,range);
}
void groundImpact(const Surface& s,float power,V incoming){
    auto& e=cfg.Effects;
    auto& a=fx.slam;
    a={};a.type=kind(s);a.power=power;
    float radius=3+(clamp(e.LandingVisualMaxRadius,3,30)-3)*a.power;
    V drift=incoming-s.normal*incoming.dot(s.normal);
    a.drift=drift.normal()*clamp(drift.length()*.006f,0,.5f);
    float scale=clamp(e.HardDustScale,0,3)*(.36f+.64f*a.power);
    if(s.water){
        landingBurst(Kind::Water,s.at,scale);
        fx.ripple.set(s.at,up,radius,580);
        return;
    }
    auto material=GroundBreaks::material(s);
    fx.ground.stamp(s,material,power);
    fx.ground.place(s,material);
    // Reserve the first slot for the requested dust even under a low burst cap.
    bool puff=landingBurst(a.type,s.at,scale);
    if(e.PowerParticles&&fx.custom){
        if(material!=GroundBreaks::Count)fx.budget.emit("bw_debris",s.at,scale,true,pack);
        fx.budget.emit("bw_pressure",s.at,.5f+.5f*power,true,pack);
    }
    if(puff)
        a.pulse.set(s.at,s.normal,radius,Time(clamp(e.LandingDustTailMs,0,5000)));
    else startCloud(s,false,power);
}
void hardLanding(const Surface& s,const ContactEvent& contact){
    float threshold=cfg.Landing.ShockwaveMinSpeed;
    float u=clamp((contact.speed-threshold)/clamp(cfg.Effects.LandingFullSpeed-threshold,1,10000),0,1);
    groundImpact(s,u*u*(3-2*u),contact.incoming);
}
void aftermath(){
    auto& a=fx.slam;auto& pulse=a.pulse;
    if(!pulse.live())return;
    float ms=float(now-pulse.start);
    float strength=clamp(cfg.Effects.HardDustScale,0,3)*(.33f+.67f*a.power);
    // Without the custom pack, draw a few ballistic chips around the original contact.
    if(!fx.custom&&ms>=60&&a.type!=Kind::Water&&a.type!=Kind::Metal){
        for(int i=0;i<8;i++){
            float t=(ms-60-i*12)*.001f;
            float vz=2.2f+.31f*i;
            if(t<0||t>2*vz/9.81f)continue;
            V d=radial(pulse.normal,i*2.4f)+a.drift;
            V p=pulse.origin+d*(t*(1+a.power))+pulse.normal*(t*(vz-4.905f*t));
            line(p,p+d*.035f,103,95,89,int(155*(1-pulse.phase())));
        }
    }
    if(!fx.custom&&ms>=60&&ms<180&&a.type==Kind::Road){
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
    int slot=1+int(t*(fx.custom?5:12));
    if(slot<=a.clouds)return;
    a.clouds=slot;
    V d=radial(pulse.normal,slot*2.4f);
    float r=pulse.size*t*(2-t);
    V p=pulse.origin+d*r;
    Surface s=below(p+up*.52f,1.1f);
    if(!s.valid||s.water!=(a.type==Kind::Water))return;
    landingBurst(kind(s),s.at,strength*(1-t)*(1-t)*(1+d.dot(a.drift)));
}

// A controlled dive ends at the floor probe. The flight flag stays set
// for Landing_Fist, so waiting for it to clear would delay the hit by 750 ms.
void updateImpact(){
    auto* impact=Impact::current;
    if(!impact)return;
    const auto& c=events.contact;
    bool manual=c.kind!=Landing::None;
    State state=flight.current;
    if(!cfg.Effects.HardLanding||c.kind==Landing::Soft||state==State::SoftDescent||
       state==State::SoftTouchdown||(!manual&&(impactPose(state)||state==State::LandingRecovery||
       (flight.air&&flight.landed)))){
        impact->CancelFall();
        impact->TickEffects();
        return;
    }
    Surface support=c.support;
    if(manual){
        impact->TickEffects();
        auto site=visible(support,frame.pos,cfg.Landing.ContactHeight+.12f);
        if(!support.valid||!site.valid||site.water||!fixedSupport(support.object)){
            impact->CancelFall();
            return;
        }
        if(!impact->TriggerGroundCrack(frame.hero,c.speed,&support.at.z))return;
    }else{
        // Non-flight falls use the native in-air transition and cached frame velocity.
        if(!impact->Update(frame.hero,flight.air))return;
        support=solidBelow(frame.pos,2.1f);
        if(!support.valid)support={{},up,0,0,true,false};
    }
    const auto& hit=impact->LastHit();
    support.at={hit.x,hit.y,hit.z};
    if(fixedSupport(support.object)&&kind(support)!=Kind::Metal){
        Time life=Time(impact->Config().DecalDuration*1000.f+.5f);
        fx.cracks.place(support,Landing::Hard,hit.speed,hit.size,life);
        fx.ground.place(support,GroundBreaks::material(support));
    }
    if(cfg.Effects.DebugFx){
        char info[112];
        sprintf(info,"speed %.1f m/s, size %.1f m, radius %.1f m, force %.1f",hit.speed,hit.size,hit.radius,hit.force);
        logLine("BW72 LandingImpact",info);
    }
}
}
