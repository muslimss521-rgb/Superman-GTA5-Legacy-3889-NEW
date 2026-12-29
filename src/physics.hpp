#pragma once
namespace BW {
float filterGain(float k){return 1-float(exp(double(-clamp(k,.1f,100)*dt)));}
float wrap(float a){
    while(a>180)a-=360;
    while(a< -180)a+=360;
    return a;
}
struct FlightCamera {
    float pitch;
    V forward(float vertical,bool hover){
        auto& c=cfg.Camera;
        float cap=clamp(c.MaxPitch,1,90);
        float target=clamp(frame.rotation.x,-cap,cap);
        if(fabs(target)<c.PitchDeadZone||hover)target=0;
        if(vertical&&!hover)target=vertical*cap;
        pitch+=(target-pitch)*filterGain(c.PitchResponse);
        float a=hover?0:pitch*rad;
        return V{-frame.right.y,frame.right.x,0}*cosine(a)+up*sine(a);
    }
};
struct Quaternion {
    float x,y,z,w;
    static Quaternion angles(float yaw,float pitch,float roll){
        float a=yaw*rad*.5f,b=pitch*rad*.5f,c=roll*rad*.5f;
        float i=sine(a),j=sine(b),k=sine(c),u=cosine(a),v=cosine(b),w=cosine(c);
        return {u*j*w-i*v*k,u*v*k+i*j*w,i*v*w+u*j*k,u*v*w-i*j*k};
    }
    Quaternion slerp(Quaternion q,float t)const{
        float d=x*q.x+y*q.y+z*q.z+w*q.w;
        if(d<0){d=-d;q={-q.x,-q.y,-q.z,-q.w};}
        float a=1-t,b=t;
        if(d<.9995f){
            float angle=float(acos(double(d))),den=sine(angle);
            a=sine(angle*(1-t))/den;b=sine(angle*t)/den;
        }
        Quaternion r{x*a+q.x*b,y*a+q.y*b,z*a+q.z*b,w*a+q.w*b};
        float norm=float(sqrt(double(r.x*r.x+r.y*r.y+r.z*r.z+r.w*r.w)));
        return {r.x/norm,r.y/norm,r.z/norm,r.w/norm};
    }
};
struct FlightRotation {
    float yaw,pitch,roll;
    Quaternion q;
    void start(){yaw=real(GET_ENTITY_HEADING,frame.hero);pitch=roll=0;q=Quaternion::angles(yaw,0,0);}
    void update(State s,float x,float angle){
        auto& r=cfg.FlightRotation;
        bool hover=hovering(s),level=landingState(s)||s==State::TakeOff||GetPriority(s)==95||s==State::Brake||s==State::AirStop;
        float turn=level?0:wrap(frame.rotation.z-yaw);
        float limit=dt*r.YawRate;
        yaw=wrap(yaw+clamp(turn*filterGain(r.YawResponse),-limit,limit));
        float cap=hover?r.HoverMaxRoll:supersonic(s)?r.SuperBoostMaxRoll:powered(s)?r.BoostMaxRoll:r.FlightMaxRoll;
        cap=clamp(cap,0,65);
        // The YCD has already rotated the root. Apply only the residual tilt.
        Text pose=animations.main.name;
        bool custom=is(animations.main.dict,"gtaxdev@flight");
        float baked=custom?(strstr(pose,"left")?-1.f:strstr(pose,"right")?1.f:0.f):0.f;
        float offset=custom?(strstr(pose,"climb")?24.f:strstr(pose,"dive")?-28.f:0.f):0.f;
        float bank=clamp(x*cap-turn*r.TurnBank,-cap,cap)-baked*(hover?19.f:38.f);
        float maxPitch=clamp(r.MaxPitch,1,65);
        float target=level||hover?0:clamp(angle*cfg.Flight.PitchScale-offset,-maxPitch,maxPitch);
        // Fade into a head-down pose. The three dive clips already supply
        // 102, 112 and 116 degrees of forward rotation respectively.
        if(!level&&!hover&&custom&&strstr(pose,"dive")){
            float residual=is(pose,"superboost_dive")?-64.f:is(pose,"boost_dive")?-68.f:-78.f;
            target+=(residual-target)*clamp((-angle-60.f)/29.9f,0,1);
        }
        float gain=filterGain(r.TiltResponse);
        pitch+=(target-pitch)*gain;roll+=((level?0:clamp(bank,-cap,cap))-roll)*gain;
        q=q.slerp(Quaternion::angles(yaw,pitch,roll),gain);
        call(SET_ENTITY_QUATERNION,frame.hero,q.x,q.y,q.z,q.w);
    }
};
struct FlightPhysics {
    V velocity;
    float anchor;
    bool holding;
    void integrate(V desired,float gain,bool hold){
        auto& h=cfg.Hover;
        if(hold){
            if(!holding)anchor=frame.pos.z;
            desired.z=clamp((anchor-frame.pos.z)*h.HeightGain,-h.MaxCorrection,h.MaxCorrection);
        }
        holding=hold;
        velocity=velocity+(desired-velocity)*smoothGain(gain,dt);
        if(velocity.length()<h.StopEpsilon&&desired.length()<h.StopEpsilon)velocity={};
    }
};
struct LandingController {
    float distance,approach;
    bool valid,obstacle,preparing;
    Time approachStart;
    Timer probe;
    bool surface(V end,float& gap){
        int hit=0,entity=0;Slots p{},n{};
        int ticket=call(PROBE,frame.pos,end,19,frame.hero,7);
        if(call(_GET_RAYCAST_RESULT,ticket,&hit,&p,&n,&entity)!=2||!hit)return false;
        gap=frame.pos.z-p.z;
        return n.z>=cfg.Landing.MinGroundNormal&&gap>=0;
    }
    void scan(V v,bool lower){
        auto& l=cfg.Landing;
        float horizon=clamp(l.PredictionSeconds,dt,.6f);
        float descent=clamp(-v.z,0,1000);
        obstacle=false;
        if(!lower&&!preparing&&descent<l.MinimumDescent&&v.length()<20&&!probe.every(100))return;
        float depth=clamp(l.ProbeDepth+descent*horizon,5,500);
        distance=frame.height;
        valid=surface(frame.pos-up*depth,distance);
        if(v.length()>20){
            float ahead=-1;
            bool floor=surface(frame.pos+v*horizon,ahead);
            obstacle=!floor&&ahead>=0;
            if(floor&&descent>0&&(!valid||ahead<distance)){valid=true;distance=ahead;}
        }
        if(!valid)distance=frame.height;
    }
    bool dive(V v)const{
        auto& l=cfg.Landing;
        float speed=v.length();
        return valid&&speed>=clamp(l.DiveMinSpeed,1,1000)&&
            -v.z>=speed*cosine(clamp(l.DiveTolerance,0,10)*rad);
    }
    bool prepareManual(V v,bool manual){
        auto& l=cfg.Landing;
        float down=-v.z;
        if(!valid||!manual||
            distance>l.PrepareHeight+clamp(down*l.PredictionSeconds,0,300)){
            preparing=false;return false;
        }
        if(!preparing){approach=down;approachStart=now;}
        preparing=true;
        return true;
    }
};
}
