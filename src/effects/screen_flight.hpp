#pragma once
namespace BW::Fx {
// Project in the camera used for this frame. GET_SCREEN_COORD can still
// describe the previous view after the high-speed movement correction.
struct FlightView {
    float aspect,focus;
    bool point(V pos,float& x,float& y)const{
        if(!fx.chase.id&&project(pos,x,y))return x>=0&&x<=1&&y>=0&&y<=1;
        V offset=pos-frame.cam;
        float z=offset.dot(frame.dir);
        if(z<.1f)return false;
        x=.5f+offset.dot(frame.right)*focus/(aspect*z);
        y=.5f-offset.dot(frame.vertical)*focus/z;
        return x>=0&&x<=1&&y>=0&&y<=1;
    }
};
void screenFeet(Screen::Packet& p,const FlightView& view,V correction){
    auto& e=cfg.Effects;
    float alpha=fx.lastAlpha;
    if(fx.fading)alpha*=1-clamp(float(now-fx.fadeStart)/clamp(e.TrailFadeMs,1,1000),0,1);
    if(alpha<=0)return;
    V axis=fx.trailAxis;
    if(axis.length()<.5f)axis=frame.dir;
    float speed=clamp(fx.trailSpeed/710.f,0,1);
    for(int i=0;i<2;++i){
        float outer=fx.trails[i].id?0:limbAlpha(i)*alpha;
        float inner=fx.trails[i+2].id?0:limbAlpha(i+2)*alpha;
        if(outer<=0&&inner<=0)continue;
        V heel{};
        if(!heelPoint(i,correction,heel))continue;
        Screen::Strip s{};
        if(!view.point(heel,s.x,s.y))continue;
        // Look back along the 3D flight path, stopping short of the near
        // plane. At 710 m/s the preceding frame can be behind the camera.
        float depth=clamp((heel-frame.cam).dot(frame.dir),.25f,16);
        float dx=-axis.dot(frame.right)*view.focus;
        float dy=axis.dot(frame.vertical)*view.focus;
        float along=axis.dot(frame.dir);
        dx+=(s.x-.5f)*view.aspect*along;
        dy+=(s.y-.5f)*along;
        // Keep the two wakes separate in a nearly head-on rear view.
        float straight=clamp((along-.82f)/.18f,0,1);
        dx+=(i==0?-.044f:.044f)*straight;
        dy+=.115f*straight;
        float norm=float(sqrt(dx*dx+dy*dy));
        if(norm<.001f){dx=i==0?-.25f:.25f;dy=1;norm=1.031f;}
        float span=clamp((.105f+.21f*speed)*clamp(6.f/depth,.7f,1.3f),.085f,.4f);
        s.dx=dx*span/(view.aspect*norm);s.dy=dy*span/norm;
        s.width=clamp((.009f+.0026f*fx.trailSize)*clamp(6.f/depth,.7f,1.4f),.006f,.038f);
        s.outer=outer;s.inner=inner;s.coreScale=clamp(e.FootTrailInnerScale,.1f,1);
        p.foot[i]=s;
    }
}
void screenWave(Screen::Packet& p,const FlightView& view){
    if(!fx.sonic.live()||!fx.waveClock.started)return;
    auto& e=cfg.Effects;
    float ms=float(now-fx.waveClock.start);
    float t=clamp(ms/clamp(e.SuperBoostConeMs,1,1000),0,1);
    float x=.5f,y=.5f;
    if(!view.point(frame.pos,x,y))return;
    float sweep=t*(.4f+.6f*t);
    p.x=x+(.5f-x)*sweep;p.y=y+(.5f-y)*sweep;
    // The front grows from the actor to the viewport corners, including
    // ultrawide screens. The two refractions have independent lifetimes.
    float corner=.5f*float(sqrt(1+view.aspect*view.aspect));
    float size=clamp(e.SonicBoomFXSize,.05f,4);
    float start=.056f*clamp(e.RingStartScale,.1f,4)*size;
    float end=corner*clamp(e.RingCameraScale/2.8f,.3f,2)*clamp(size,.5f,1.5f);
    p.radius=start+(end-start)*sweep;
    if(!fx.ring.id&&t<1)p.ring=ringOpacity(t)*clamp((1-t)*5,0,1);
    if(!e.AirDistortion)return;
    auto lens=[&](int duration,int id,float strength,float& radius,float& amount){
        if(id||duration<=0||ms>=duration)return;
        float u=ms/clamp(duration,1,2000);
        float a=start*clamp(e.DistortionStartScale,.1f,4);
        float b=corner*clamp(e.DistortionCameraScale/1.25f,.2f,2);
        radius=a+(b-a)*u*(.42f+.58f*u);
        amount=strength*clamp((1-u)*4,0,1);
    };
    lens(e.DistortionMs,fx.echo.id,.027f,p.fastRadius,p.fast);
    lens(e.SlowDistortionMs,fx.slowWave.id,.016f,p.slowRadius,p.slow);
}
void screenFlight(bool air,V correction={}){
    Screen::Packet p{};
    bool missingFoot=fx.lastAlpha>0&&(!fx.trails[0].id||!fx.trails[1].id||
                                     !fx.trails[2].id||!fx.trails[3].id);
    bool missingCloud=fx.mistAlpha>0&&!fx.condensation.id;
    if(air&&!fx.submerged&&!senses.camera&&screenAllowed()&&(fx.sonic.live()||missingFoot||missingCloud)){
        float fov=fx.chase.id?fx.chase.view:real(GET_GAMEPLAY_CAM_FOV);
        FlightView view{clamp(real(GET_ASPECT_RATIO,0),1,4),.5f/float(tan(clamp(fov,25,100)*rad*.5f))};
        p.aspect=view.aspect;p.phase=float(now%480)*(.001f/.48f);
        p.angle=flowAngle();
        if(missingCloud&&view.point(fx.mistPoint,p.mistX,p.mistY)){
            float depth=clamp((fx.mistPoint-frame.cam).dot(frame.dir),.25f,16);
            p.mistRadius=clamp(.72f*fx.mistSize*view.focus/depth,.045f,.17f);
            p.mist=fx.mistAlpha;
        }
        screenFeet(p,view,correction);
        screenWave(p,view);
    }
    if(p.live()!=fx.usingScreen){
        fx.usingScreen=p.live();
        if(fx.usingScreen)logLine("Flight FX using embedded YPT masks",Screen::status());
    }
    Screen::submit(p,now);
}
}
