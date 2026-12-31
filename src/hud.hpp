#pragma once
namespace BW {
void rect(float x,float y,float w,float h,int r,int g,int b,int a=255){
    call(DRAW_RECT,x,y,w,h,r,g,b,a,0);
}
void label(Text s,float x,float y,float scale){
    call(SET_TEXT_FONT,4);call(SET_TEXT_SCALE,0.f,scale);call(SET_TEXT_COLOUR,245,245,255,255);
    call(SET_TEXT_OUTLINE);call(TEXT_BEGIN,"STRING");call(TEXT_ADD,s);call(TEXT_END,x,y,0);
}
void reticle(){
    auto& r=cfg.Reticle;
    if(!r.Enabled||(!combat.enabled&&!r.AlwaysOn))return;
    float x=frame.rx,y=frame.ry,w=r.Size,h=w*clamp(real(GET_ASPECT_RATIO,0),1,4);
    if(is(r.Style,"shield")){
        for(int i=0;i<13;i++){
            float u=i/12.f;
            float width=u<.3f?.62f+u*1.25f:(1-u)/.7f;
            for(int sign=-1;sign<=1;sign+=2){
                rect(x+sign*w*width,y+h*(2*u-1),w*.23f,h*.24f,235,32,28);
                rect(x+sign*w*width*.7f,y+h*(2*u-1)*.7f,w*.16f,h*.18f,250,195,36);
            }
        }
        rect(x,y-h,w*1.35f,h*.2f,235,32,28);rect(x,y-h*.7f,w,h*.15f,255,191,34);
    }else for(int sign=-1;sign<=1;sign+=2){
        rect(x+sign*w*.78f,y,w,h*.16f,r.ColorR,r.ColorG,r.ColorB);
        rect(x,y+sign*h*.78f,w*.16f,h,r.ColorR,r.ColorG,r.ColorB);
    }
    rect(x,y,w*.2f,h*.2f,r.ColorR,r.ColorG,r.ColorB);
}
void marker(int e,bool locked){
    float x=0,y=0;
    if(!project(where(e)+up*.5f,x,y))return;
    int r=locked?255:55,g=locked?70:205;
    for(int s=-1;s<=1;s+=2){
        rect(x+s*.009f,y,.0013f,.048f,r,g,255,210);
        rect(x,y+s*.024f,.018f,.002f,r,g,255,210);
    }
}
Timer notice;
Text message;
void notify(Text s){message=s;notice.set(1650);}
void diagnostics(){
    if(!cfg.Debug.Enabled)return;
    auto& t=animations.main;
    char line[360];
    float y=cfg.Debug.Y;
    auto row=[&](){label(line,cfg.Debug.X,y,.30f);y+=.023f;};
    sprintf(line,"State %s (%d)   %u ms",title(flight.current),flight.priority,now-flight.entered);row();
    sprintf(line,"Previous %s   Request %s",title(flight.previous),title(flight.requested));row();
    sprintf(line,"Dict %.70s",t.dict);row();
    sprintf(line,"Clip %.56s   %.2f   %s",t.name,t.progress,t.playing?"playing":"waiting");row();
    sprintf(line,"Blend %d ms   speed %.2f",t.blend,AnimationBlending::speed(t.blend));row();
    V v=vector(GET_ENTITY_VELOCITY,frame.hero);
    sprintf(line,"Actual %.1f  Command %.1f  Vz %.1f  Ground %.2f m",v.length(),flight.velocity.length()*rate(),v.z,flight.air?flight.ground.distance:frame.height);row();
    sprintf(line,"Pitch %.1f   Roll %.1f   Yaw %.1f",flight.rotation.pitch,flight.rotation.roll,flight.rotation.yaw);row();
    sprintf(line,"Recoveries %d   Restarts %d   %.0f FPS",animations.watch.count,animations.watch.restarts,1.f/dt);row();
}
void speedometer(){
    const auto& meter=cfg.Speedometer;
    if(!meter.Enabled||(!flight.sprinting&&(!flight.air||flight.landed)))return;
    float scale=clamp(meter.Scale,.6f,1.6f);
    float unit=scale*1.77778f/clamp(real(GET_ASPECT_RATIO,0),1.25f,4);
    float w=.118f*unit,h=.064f*scale;
    float x=clamp(meter.X,.025f+w*.5f,.975f-w*.5f);
    float y=clamp(meter.Y,.025f+h*.5f,.975f-h*.5f);
    float top=flight.sprinting?cfg.SuperSpeed.SonicRunKmh:cfg.SuperBoost.SpeedKmh;
    if(flight.fast&&flight.climbSeconds>0)top=clamp(cfg.SuperBoost.HyperUpMaxMps*3.6f,top,10800);
    if(top<=0)top=cfg.Flight.SupersonicSpeed*clamp(cfg.SuperBoost.SpeedScale,.1f,5)*flight.speedScale()*3.6f;
    float fill=clamp(frame.speedKmh/clamp(top,1,10800),0,1);
    float left=x-w*.43f,barY=y+h*.34f;
    bool boost=powered(flight.current)||flight.sonicRun;
    int red=boost?255:74,green=flight.fast?81:boost?185:202,blue=boost?62:255;
    rect(x,y-.046f*scale,w,.028f*scale,9,16,26,210);
    label(flight.sprinting?(flight.sonicRun?"BW47  SONIC RUN":"BW47  RUN"):boost?(flight.fast?"BW47  SUPERBOOST":"BW47  BOOST"):"BW47  FLIGHT",left,y-.062f*scale,.30f*scale);
    rect(x,y,w,h,9,16,26,186);
    rect(x,barY,w*.86f,.004f*scale,70,83,98,220);
    if(fill>0)rect(left+w*.43f*fill,barY,w*.86f*fill,.004f*scale,red,green,blue);
    char digits[16];
    sprintf(digits,"%d",int(clamp(frame.speedKmh,0,99999)+.5f));
    label(digits,left,y-.031f*scale,.57f*scale);
    label("KM/H",x+.012f*unit,y-.018f*scale,.32f*scale);
}
void drawHud(){
    diagnostics();
    if(cfg.General.Notifications&&notice.busy())label(message,.39f,.83f,.44f);
    reticle();
    if(combat.target&&cfg.Combat.ShowTargetMarker)marker(combat.target,true);
    if(senses.xray||senses.hearing){
        float range=senses.hearing?cfg.SuperHearing.Radius:cfg.XRay.Range;
        around(frame.pos,range,1,[&](int e,V d,int){
            bool x=senses.xray&&cfg.XRay.Markers&&d.length()<cfg.XRay.Range;
            bool h=senses.hearing&&(cfg.SuperHearing.HighlightThroughWalls||call(HAS_ENTITY_CLEAR_LOS_TO_ENTITY,frame.hero,e,17));
            if((x||h)&&living(e))marker(e,false);
        });
    }
    auto& g=cfg.General;if(!g.ShowHud)return;
    speedometer();
    float x=g.HudX,y=g.HudY;
    auto row=[&](Text s){label(s,x,y,g.HudScale);y+=.031f;};
    row("~b~BlackWhite");row(cfg.laser[vision.index].Name);
    if(combat.enabled)row("Combat");
    if(shield)row("Invincible");
    if(flight.air)row(flight.fast?"SuperBoost":powered(flight.current)?"Boost":hovering(flight.current)?"Hover":"Flight");
    if(slow)row("Bullet time");
    auto meter=[&](float elapsed,Timer rest,int maxMs,int wait){
        if(!cfg.Overheat.Enabled||maxMs<=0||(elapsed<=0&&!rest.busy()))return;
        float v=rest.busy()?float(rest.end-now)/clamp(wait,1,1000000):elapsed/maxMs;
        rect(x+.06f,y+.005f,.12f,.009f,12,17,28,185);
        rect(x+.06f*v,y+.005f,.12f*v,.008f,255,rest.busy()?45:170,24);y+=.018f;
    };
    meter(vision.heat.ms,vision.heat.rest,cfg.Overheat.LaserMaxMs,cfg.Overheat.LaserCooldownMs);
    meter(powers.breath.held?float(now-powers.breath.start):0.f,powers.breath.rest,cfg.Overheat.BreathMaxMs,cfg.Overheat.BreathCooldownMs);
    if(cfg.Cooldowns.ShowHud){
        struct Item {Action id;Text name;};
        Item items[]={{Fly,"Jump"},{ThunderClap,"Clap"},{GroundPound,"Ground pound"},{Piledrive,"Piledrive"},
            {SolarFlare,"Solar flare"},{Takedown,"Takedown"},{UppercutLaunch,"Uppercut"},{BulletTime,"Bullet time"}};
        char s[80];
        for(auto item:items)if(cooldown[item.id].busy()){
            sprintf(s,"%s  %us",item.name,(cooldown[item.id].end-now+999)/1000);row(s);
        }
    }
}
}
