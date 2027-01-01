#pragma once
namespace BW {
float filterGain(float k){return 1-float(exp(double(-clamp(k,.1f,100)*dt)));}
float wrap(float a){
    while(a>180)a-=360;
    while(a< -180)a+=360;
    return a;
}
float steeringStep(float delta,float rate,float response){
    // Integrate the capped turn and the final easing within the same frame.
    rate=clamp(rate,30,1080);response=clamp(response,.1f,100);
    float error=float(fabs(delta)),boundary=rate/response;
    float linear=clamp((error-boundary)/rate,0,dt);
    float remaining=(error-rate*linear)*float(exp(-double(response*(dt-linear))));
    return (delta<0?-1.f:1.f)*(error-remaining);
}
// Ease into a capped turn. Drive the velocity vector and the body from
// this same heading, including the first frames of a direction reversal.
float smoothCourse(float yaw,float& guide,float target,float rate,float response,float ease=22.f){
    guide=wrap(guide+steeringStep(wrap(target-guide),rate,response));
    return wrap(yaw+wrap(guide-yaw)*filterGain(ease));
}
V course(float yaw){return {-sine(yaw*rad),cosine(yaw*rad),0};}
struct FlightCamera {
    float pitch,lastYaw,side;
    bool sampled;
    Timer sideHold;
    float steering(float strafe){
        // GTA positive yaw turns to the left. Never feed pose selection into velocity.
        float delta=sampled?wrap(frame.rotation.z-lastYaw):0;
        lastYaw=frame.rotation.z;sampled=true;
        if(reversing()||fabs(strafe)>cfg.Animation.DirectionThreshold){
            side=0;sideHold={};return strafe;
        }
        if(fabs(delta)>dt*18.f){
            side=delta>0?-1.f:1.f;
            sideHold.set(cfg.Animation.DirectionHoldMs+90);
        }
        return sideHold.busy()?side:strafe;
    }
    V forward(float vertical,bool hover){
        auto& c=cfg.Camera;
        float cap=clamp(c.MaxPitch,1,90);
        float target=clamp(frame.rotation.x,-cap,cap);
        if(fabs(target)<c.PitchDeadZone)target=0;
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
    float yaw,pitch,roll,rootYaw,releaseYaw,guide;
    bool turning;
    Time releaseStart;
    // Root yaw at six-frame intervals from the 37-frame V4 turns.
    float turnOffset(){
        if(reversing()){
            turning=true;
            bool positive=strstr(animations.main.name,"_Turn_Forward")!=nullptr;
            constexpr float curve[]={0,5,35,90,145,175,180};
            float t=clamp(animations.main.progress,0,1)*6;
            int i=t>=6?5:int(t);
            float a=curve[i]+(curve[i+1]-curve[i])*(t-i);
            float weight=clamp(float(animations.main.age())/animations.main.blend,0,1);
            rootYaw=(positive?a-180:-a)*weight;
        }else{
            if(turning){turning=false;releaseStart=now;releaseYaw=rootYaw;}
            if(rootYaw!=0)rootYaw=releaseYaw*(1-clamp(float(now-releaseStart)/
                clamp(float(animations.main.blend),60,2000),0,1));
        }
        return rootYaw;
    }
    Quaternion q;
    // Longitudinal axis of the pose sent to GTA. Roll rotates the heel
    // positions about this axis. Root yaw compensation belongs to the clip.
    V forward()const{return course(yaw)*cosine(pitch*rad)+up*sine(pitch*rad);}
    void start(){turning=false;rootYaw=releaseYaw=0;guide=yaw=real(GET_ENTITY_HEADING,frame.hero);pitch=roll=0;q=Quaternion::angles(yaw,0,0);}
    void update(State s,float x,float angle,float headingOffset=0){
        auto& r=cfg.FlightRotation;
        bool hover=hovering(s),level=(landingState(s)&&s!=State::LandingPrepare)||s==State::TakeOff||GetPriority(s)==95||s==State::Brake||s==State::AirStop;
        // The lift keeps pitch and bank level. Horizontal input can already steer.
        bool keepYaw=level&&!(s==State::TakeOff&&(fabs(x)>.15f||fabs(input.y)>.15f));
        float turn=keepYaw?0:wrap(frame.rotation.z+headingOffset-yaw);
        float rate=reversing()?130.f:r.YawRate*(supersonic(s)?.82f:powered(s)?.9f:.72f);
        if(keepYaw)guide=yaw;
        else yaw=smoothCourse(yaw,guide,yaw+turn,rate,r.YawResponse*1.25f,13.f);
        float cap=hover?r.HoverMaxRoll:supersonic(s)?r.SuperBoostMaxRoll:powered(s)?r.BoostMaxRoll:r.FlightMaxRoll;
        cap=clamp(cap,0,65);
        // The YCD has already rotated the root. Apply only the residual tilt.
        Text pose=animations.main.name;
        bool custom=is(animations.main.dict,"gtaxdev@flight");
        float baked=custom?(strstr(pose,"left")?-1.f:strstr(pose,"right")?1.f:0.f):0.f;
        float offset=custom?(strstr(pose,"climb")?24.f:strstr(pose,"dive")?-28.f:0.f):0.f;
        float bank=clamp(x*cap-turn*r.TurnBank,-cap,cap)-baked*(hover?19.f:38.f);
        float maxPitch=clamp(r.MaxPitch,1,85);
        float target=level?0:clamp(angle*cfg.Flight.PitchScale-offset,-maxPitch,maxPitch);
        if(v4Active()){
            // Keep the tilt relative to the pose already supplied by the clip.

            if(strstr(pose,"_Turn_"))bank=0;
            if(!level&&!hover&&strstr(pose,"Flying_")){
                float vertical=clamp((fabs(angle)-55.f)/34.9f,0,1);
                target+=(clamp(angle,-89.9f,89.9f)-target)*vertical;
            }
        }
        // Fade into a head-down pose. The three dive clips already supply
        // 102, 112 and 116 degrees of forward rotation respectively.
        if(!level&&!hover&&custom&&strstr(pose,"dive")){
            float residual=is(pose,"superboost_dive")?-64.f:is(pose,"boost_dive")?-68.f:-78.f;
            target+=(residual-target)*clamp((-angle-60.f)/29.9f,0,1);
        }
        // Preserve the clip and its root correction. Landing uses its own pitch.
        if(hover||cruising(s)||powered(s)){
            float limit=supersonic(s)?r.SuperPitch:powered(s)?r.BoostPitch:
                        s==State::HoverIdle?r.IdlePitch:r.SlowPitch;
            limit=clamp(limit,1,90);
            target=clamp(target,-limit,limit);
        }
        float gain=filterGain(r.TiltResponse*(hover||cruising(s)?.8f:1.f));
        float rollGain=filterGain(r.TiltResponse*(fabs(bank)<fabs(roll)?.78f:1.f));
        pitch+=(target-pitch)*gain;roll+=((level?0:clamp(bank,-cap,cap))-roll)*rollGain;
        // Pitch, bank and course are already filtered. A second yaw filter
        // would leave the body facing away from the actual travel direction.
        q=Quaternion::angles(yaw,pitch,roll);
        // Subtract authored root yaw after smoothing the world orientation.
        float half=-turnOffset()*rad*.5f,c=cosine(half),k=sine(half);
        call(SET_ENTITY_QUATERNION,frame.hero,c*q.x-k*q.y,c*q.y+k*q.x,c*q.z+k*q.w,c*q.w-k*q.z);
    }
};
struct FlightPhysics {
    V velocity;
    float anchor;
    bool holding;
    void integrate(V desired,float gain,bool hold){
        auto& h=cfg.Hover;
        float correction=0;
        if(hold){
            if(!holding)anchor=frame.pos.z;
            // Do not feed the previous climb rate back into the height servo.
            float gap=anchor-frame.pos.z;
            float limit=clamp(h.MaxCorrection,0,float(fabs(gap))/dt);
            if(fabs(gap)>.002f)correction=clamp(gap*h.HeightGain,-limit,limit);
            velocity.z=desired.z=0;
        }
        holding=hold;
        accelerate(desired,gain);
        if(hold)velocity.z=correction;
    }
    void accelerate(V desired,float gain){
        auto& h=cfg.Hover;
        float speed=velocity.length(),target=desired.length();
        float response=smoothGain(gain,dt);
        V blended=velocity+(desired-velocity)*response;
        if(speed>.001f&&target>.001f){
            // A normal bank already follows the filtered body course. For a
            // strafe or reversal, blend the vectors through zero instead of
            // redirecting the entire previous speed in one frame.
            float alignment=velocity.dot(desired)/(speed*target);
            float follow=clamp((alignment-.96f)/.036f,0,1);
            V courseVelocity=desired*((speed+(target-speed)*response)/target);
            blended=blended+(courseVelocity-blended)*(follow*follow);
        }
        velocity=blended;
        if(velocity.length()<h.StopEpsilon&&target<h.StopEpsilon)velocity={};
    }
};
struct LandingController {
    float distance,approach;
    bool valid;
    Timer probe;
    Fx::Surface support;
    V incoming;
    bool contact()const{return valid&&distance-cfg.Landing.ContactHeight<=.030001f;}
    void scan(V v,bool lower){
        auto& l=cfg.Landing;
        float horizon=clamp(l.PredictionSeconds,dt,.6f);
        float descent=clamp(-v.z,0,1000);
        if(!lower&&descent<l.MinimumDescent&&v.length()<20&&!probe.every(100))return;
        float depth=clamp(l.ProbeDepth+descent*horizon,5,500);
        distance=frame.height;
        support=Fx::solidBelow(frame.pos,depth);
        valid=support.valid;
        if(valid)distance=frame.pos.z-support.at.z;
        // Only a floor directly below the ped can confirm touchdown.
        if(!valid)distance=frame.height;
    }
    float softSpeed(float speed)const{
        auto& l=cfg.Landing;
        float cap=clamp(l.SoftMaxSpeed,.5f,30.f);
        float contact=clamp(l.SoftContactSpeed,.1f,cap);
        float zone=clamp(l.SoftBrakeHeight,.1f,20.f);
        float gap=valid?clamp(distance-l.ContactHeight,0,zone):zone;
        // v^2 = v_contact^2 + 2*a*gap, with constant braking over the last zone.
        float limit=float(sqrt(double(contact*contact+(cap*cap-contact*contact)*gap/zone)));
        return clamp(speed+9.81f*dt,0,limit);
    }
    V landingStep(V command)const{
        float gap=distance-cfg.Landing.ContactHeight;
        float drop=-command.z*dt;
        float fraction=valid&&drop>gap?clamp(gap/drop,0,1):1;
        // A ray along the feet's next step can shorten this frame on a slope.
        // Confirm contact with the downward probe on the following tick.
        if(drop>.001f){
            int hit=0,entity=0;Slots p{},n{};
            V feet=frame.pos-up*cfg.Landing.ContactHeight;
            int ticket=call(PROBE,feet,feet+command*dt,19,frame.hero,7);
            if(call(_GET_RAYCAST_RESULT,ticket,&hit,&p,&n,&entity)==2&&hit&&
               n.z>=cfg.Landing.MinGroundNormal&&feet.z>p.z)
                fraction=clamp((feet.z-p.z)/drop,0,fraction);
        }
        return command*fraction;
    }
    V approachVelocity(float& pitch)const{
        pitch=frame.rotation.x< -1.f?clamp(frame.rotation.x,-89.9f,-1.f):-20.f;
        float a=pitch*rad;
        return (V{-frame.right.y,frame.right.x,0}*cosine(a)+up*sine(a))*approach;
    }
};
}
