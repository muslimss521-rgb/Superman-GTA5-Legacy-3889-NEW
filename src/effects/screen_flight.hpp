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
        // Keep increasing all the way to the surface, even at full speed.
        s.outer=intensity*(1.12f-.20f*intensity);
        p.wake[i]=s;
    }
}
void screenWave(Screen::Packet& p,const FlightView& view){
    if(!fx.sonic.live()||!fx.waveClock.started)return;
    auto& e=cfg.Effects;
    float ms=float(now-fx.waveClock.start);
    float t=clamp(ms/clamp(e.SuperBoostConeMs>0?e.SuperBoostConeMs:350,1,1000),0,1);
    float x=.5f,y=.5f;
    // A turn or an old camera sample must not cancel an in-progress shock.
    if(!view.point(frame.pos,x,y))x=y=.5f;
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
    if(e.SuperBoostConeMs>0&&!fx.ring.id&&t<1)p.ring=ringOpacity(t)*clamp((1-t)*5,0,1);
    if(!e.AirDistortion)return;
    auto lens=[&](int duration,float strength,float& radius,float& amount){
        if(duration<=0||ms>=duration)return;
        float u=ms/clamp(duration,1,2000);
        float a=.056f*clamp(e.RingStartScale,.1f,4)*size*clamp(e.DistortionStartScale,.1f,4);
        float b=corner*clamp(e.DistortionCameraScale/1.25f,.2f,2);
        radius=a+(b-a)*u*(.42f+.58f*u);
        amount=strength*clamp((1-u)*4,0,1);
    };
    lens(e.DistortionMs,.044f,p.fastRadius,p.fast);
    lens(e.SlowDistortionMs,.026f,p.slowRadius,p.slow);
}
// Landing ends flight ownership before the mark expires. Continue to
// project its sampled world coordinates through the active camera on foot.
void screenGround(Screen::Ground& out){
    bool active=false;
    for(const auto& m:fx.cracks.marks)if(m.opacity>0&&m.count)active=true;
    if(!active)return;
    const float fov=fx.chase.id?fx.chase.view:real(GET_GAMEPLAY_CAM_FOV);
    const float focus=1.f/float(tan(clamp(fov,25,100)*rad*.5f));
    out.aspect=clamp(real(GET_ASPECT_RATIO,0),1,4);
    // Keep off-centre aim/reticle offsets out of the projection matrix.
    Frame view{};
    view.aim(frame.rotation);
    auto point=[&](V v,float alpha){
        V d=v-frame.cam;
        return Screen::CrackVertex{d.dot(view.right)*focus/out.aspect,d.dot(view.vertical)*focus,
                                   d.dot(view.dir),alpha};
    };
    auto hero=point(frame.pos,0);
    if(hero.depth>.25f){
        out.heroDepth=hero.depth;
        out.heroX=hero.x/hero.depth;
        float unit=focus/hero.depth;
        out.top=hero.y/hero.depth+unit*1.02f;
        out.bottom=hero.y/hero.depth-unit*1.08f;
        out.radius=.42f*unit;
    }
    for(auto& m:fx.cracks.marks){
        if(!m.opacity||!m.count||(frame.cam-m.centre).dot(m.normal)<=.03f)continue;
        // A post pass has no game depth buffer. Hide it behind a blocked
        // sightline and let the depth-tested world triangles handle that view.
        if(m.visibility.every(85)){
            V target=m.centre+m.normal*.12f;
            auto block=trace(frame.cam,target,19);
            m.occluded=block.hit&&(block.point-frame.cam).length()+.24f<(target-frame.cam).length();
        }
        if(m.occluded)continue;
        for(int i=0;i<m.count&&out.count<Screen::Ground::capacity;++i){
            const auto& c=m.cuts[i];
            float alpha=m.opacity*(c.lip?.95f:-.95f);
            Screen::CrackVertex v[]={point(c.a,alpha),point(c.b,alpha),point(c.c,alpha),point(c.d,alpha)};
            bool left=true,right=true,below=true,above=true,behind=true;
            for(auto& q:v){
                left&=q.x< -q.depth;right&=q.x>q.depth;
                below&=q.y< -q.depth;above&=q.y>q.depth;behind&=q.depth<.05f;
            }
            if(left||right||above||below||behind)continue;
            memcpy(out.vertices+out.count*4,v,sizeof(v));++out.count;
        }
    }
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
        if(!Wake::current())screenWater(p,view);
        screenWave(p,view);
    }
    if(screenAllowed()&&!senses.camera)screenGround(p.ground);
    if(cfg.Effects.DebugFx){
        if(!fx.projectedCuts&&p.ground.count)logLine("BW72 projecting landing cracks",Screen::status());
        if(!fx.projectedLenses&&(p.fast>0||p.slow>0))
            logLine(p.fast>0&&p.slow>0?"BW72 refraction 2/2":"BW72 refraction 1/2",Screen::status());
    }
    fx.projectedCuts=int(p.ground.count);
    fx.projectedLenses=int(p.fast>0)+int(p.slow>0);
    fx.projectedRing=p.ring>0;
    fx.projectedFeet=fx.projectedHands=0;
    for(const auto& hand:p.hand)if(hand.outer>0)++fx.projectedHands;
    for(const auto& foot:p.foot)if(foot.inner>0||foot.outer>0)++fx.projectedFeet;
    if(p.live()!=fx.usingScreen){
        fx.usingScreen=p.live();
        if(fx.usingScreen)logLine("BlackWhite FX rendering",Screen::status());
    }
    Screen::submit(p,now);
}
}
