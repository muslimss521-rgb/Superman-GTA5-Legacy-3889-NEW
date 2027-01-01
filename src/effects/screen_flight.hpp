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
// Extend a ray from the heel past the camera. Clip in view space before
// perspective division so the part behind the camera never folds over.
bool projectWake(const FlightView& view,V heel,V direction,Screen::Strip& s){
    V relative=heel-frame.cam;
    float z=relative.dot(frame.dir);
    if(z<.1f||!view.point(heel,s.x,s.y))return false;
    float approach=-direction.dot(frame.dir);
    // A heel pointing back through the camera continues two metres
    // beyond its plane. Never perspective-divide the rear half of a ray.
    float reach=approach>.05f?(z+2.f)/approach:z+2.f;
    float visible=reach;
    if(z-reach*approach<.06f)visible=(z-.06f)/approach;
    float scale=visible/clamp(z-visible*approach,.06f,1000.f);
    float dx=(direction.dot(frame.right)+relative.dot(frame.right)*approach/z)*view.focus/view.aspect;
    float dy=-(direction.dot(frame.vertical)+relative.dot(frame.vertical)*approach/z)*view.focus;
    // Leave room outside the viewport for the fade. Clipping the path
    // exactly to the frame would make its last visible pixels transparent.
    auto trim=[&](float start,float d){
        if(fabs(d)>.000001f){
            float edge=((d>0?1.f:0.f)-start)/d;
            scale=clamp(scale,0,1.4f*edge);
        }
    };
    trim(s.x,dx);trim(s.y,dy);
    s.dx=dx*scale;s.dy=dy*scale;
    return s.dx*s.dx+s.dy*s.dy>.000001f;
}
void screenTrails(Screen::Packet& p,const FlightView& view,V correction){
    auto& e=cfg.Effects;
    float alpha=fx.lastAlpha;
    if(fx.fading)alpha*=1-clamp(float(now-fx.fadeStart)/clamp(e.TrailFadeMs,1,1000),0,1);
    if(alpha<=0)return;
    V axis=fx.trailAxis;
    if(axis.length()<.5f)axis=frame.dir;
    V backward=axis.normal()*(-1.f);
    for(int n=0;n<4;++n){
        bool hand=n>=2;
        int i=hand?n+2:n;
        float outer=fx.trails[i].id?0:limbAlpha(i)*alpha;
        float inner=hand?outer*.52f:fx.trails[i+2].id?0:limbAlpha(i+2)*alpha;
        if(outer<=0&&inner<=0)continue;
        V heel{};
        if(!limbPoint(i,correction,heel))continue;
        Screen::Strip s{};
        if(!projectWake(view,heel,backward,s))continue;
        float depth=clamp((heel-frame.cam).dot(frame.dir),.25f,16);
        // Project a physical width at the heel. The shader expands its
        // diffuse edge toward the camera without moving either origin.
        s.width=clamp((.095f+.018f*fx.trailSize)*view.focus/depth,.012f,.035f);
        s.outer=outer;s.inner=inner;s.coreScale=clamp(e.FootTrailInnerScale,.1f,1);
        if(hand){s.width*=.68f;p.hand[n-2]=s;}
        else p.foot[n]=s;
    }
}
// The foam lies on the wave below the hero. At 750 m/s consecutive
// physics samples can be farther apart than the camera distance. Draw
// the two near-field crests continuously between those samples.
void screenWater(Screen::Packet& p,const FlightView& view){
    float intensity=clamp(fx.wakePower*cfg.Effects.WaterSprayScale,0,1);
    if(intensity<=0)return;
    V pos=frame.pos-up*(fx.lastGap-.055f);
    if(frame.cam.z<=pos.z)return;
    V forward=V{frame.actual.x,frame.actual.y,0}.normal();
    V side=cross(forward,up);
    float depth=(pos-frame.cam).dot(frame.dir);
    if(depth<.2f||forward.dot(frame.dir)<.2f)return;
    for(int i=0;i<2;++i){
        V out=side*(i?1.f:-1.f);
        Screen::Strip s{};
        V origin=pos+out*.24f;
        V ray=(out*(.29f+.12f*intensity)-forward).normal();
        if(!projectWake(view,origin,ray,s))continue;
        s.width=clamp((.36f+.25f*intensity)*view.focus/depth,.015f,.075f);
        s.outer=clamp(1.25f*intensity,0,.92f);
        p.wake[i]=s;
    }
}
void screenWave(Screen::Packet& p,const FlightView& view){
    if(!fx.sonic.live()||!fx.waveClock.started)return;
    auto& e=cfg.Effects;
    float ms=float(now-fx.waveClock.start);
    float t=clamp(ms/clamp(e.SuperBoostConeMs,1,1000),0,1);
    float x=.5f,y=.5f;
    if(!view.point(frame.pos,x,y))return;
    // Let the billows form close to the heels before the front overtakes
    // the camera. The two refraction radii still use their own clocks.
    float sweep=t*(.14f+.86f*t*t);
    p.x=x+(.5f-x)*sweep;p.y=y+(.5f-y)*sweep;
    // A passing ring trails the body briefly. Do not bend the aim ray or
    // leave the refraction centre offset at the end of the pulse.
    V back=fx.trailAxis.length()>.5f?fx.trailAxis:fx.sonic.normal;
    float bx=0,by=0;
    float z=(frame.pos-frame.cam).dot(frame.dir);
    if(z>0&&view.point(frame.pos-back*(.36f*z),bx,by)){
        float drift=4.f*t*(1.f-t);
        p.x+=clamp(bx-x,-.08f/view.aspect,.08f/view.aspect)*drift;
        p.y+=clamp(by-y,-.08f,.08f)*drift;
    }
    // The front grows from the actor to the viewport corners, including
    // ultrawide screens. The two refractions have independent lifetimes.
    float corner=.5f*float(sqrt(1+view.aspect*view.aspect));
    float size=clamp(e.SonicBoomFXSize,.05f,4);
    float start=.038f*clamp(e.RingStartScale,.1f,4)*size;
    float end=corner*clamp(e.RingCameraScale/2.8f,.3f,2)*clamp(size,.5f,1.5f);
    p.radius=start+(end-start)*sweep;
    if(!fx.ring.id&&t<1)p.ring=ringOpacity(t)*clamp((1-t)*5,0,1);
    if(!e.AirDistortion)return;
    auto lens=[&](int duration,int id,float strength,float& radius,float& amount){
        if(id||duration<=0||ms>=duration)return;
        float u=ms/clamp(duration,1,2000);
        float a=.056f*clamp(e.RingStartScale,.1f,4)*size*clamp(e.DistortionStartScale,.1f,4);
        float b=corner*clamp(e.DistortionCameraScale/1.25f,.2f,2);
        radius=a+(b-a)*u*(.42f+.58f*u);
        amount=strength*clamp((1-u)*4,0,1);
    };
    lens(e.DistortionMs,fx.echo.id,.027f,p.fastRadius,p.fast);
    lens(e.SlowDistortionMs,fx.slowWave.id,.016f,p.slowRadius,p.slow);
}
void screenFlight(bool air,V correction={}){
    Screen::Packet p{};
    bool missingTrail=false;
    if(fx.lastAlpha>0)for(int i=0;i<trailCount;++i)
        if(!fx.trails[i].id&&limbAlpha(i)>0){missingTrail=true;break;}
    bool missingCloud=cfg.Effects.BoostBodyCloud&&fx.mistAlpha>0&&!fx.condensation.id;
    if(air&&!fx.submerged&&!senses.camera&&screenAllowed()&&(fx.sonic.live()||missingTrail||missingCloud||fx.wakePower>0)){
        float fov=fx.chase.id?fx.chase.view:real(GET_GAMEPLAY_CAM_FOV);
        FlightView view{clamp(real(GET_ASPECT_RATIO,0),1,4),.5f/float(tan(clamp(fov,25,100)*rad*.5f))};
        p.aspect=view.aspect;p.phase=float(now%480)*(.001f/.48f);
        p.angle=flowAngle();
        if(missingCloud&&view.point(fx.mistPoint,p.mistX,p.mistY)){
            float depth=clamp((fx.mistPoint-frame.cam).dot(frame.dir),.25f,16);
            p.mistRadius=clamp(.72f*fx.mistSize*view.focus/depth,.045f,.17f);
            p.mist=fx.mistAlpha;
        }
        screenTrails(p,view,correction);
        screenWater(p,view);
        screenWave(p,view);
    }
    fx.projectedRing=p.ring>0;
    fx.projectedFeet=fx.projectedHands=0;
    for(const auto& hand:p.hand)if(hand.outer>0)++fx.projectedHands;
    for(const auto& foot:p.foot)if(foot.inner>0||foot.outer>0)++fx.projectedFeet;
    if(p.live()!=fx.usingScreen){
        fx.usingScreen=p.live();
        if(fx.usingScreen)logLine("Flight FX using embedded YPT masks",Screen::status());
    }
    Screen::submit(p,now);
}
}
