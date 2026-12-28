#pragma once
namespace BW {
Timer cooldown[Actions];
bool ready(Action a,int delay){
    if(!cfg.Cooldowns.Enabled)return true;
    return cooldown[a].every(delay);
}
void wave(V center,float radius,float power,float lift,int kind=-1,float camera=0){
    around(center,radius,7,[&](int e,V d,int){
        float falloff=clamp(1-d.length()/clamp(radius,.1f,5000),.15f,1);
        shove(e,(d.normal()*power+up*lift)*falloff);
    });
    boom(center,kind);shake(camera);
}
bool slow;
float rate(){return slow&&cfg.BulletTime.PlayerMovesNormally?
    clamp(cfg.BulletTime.PlayerRateBoost/clamp(cfg.BulletTime.TimeScale,.05f,1),1,10):1;}
float smoothGain(float factor,float seconds){
    return 1-float(pow(double(1-clamp(factor,.001f,.99f)),double(seconds*60)));
}
struct Flight {
    enum Phase {Grounded,Jump,Takeoff,Hover,Cruise,Boost,Landing} phase;
    bool oneShot(Text spec,int length){
        if(body.spec(spec,length,0))return true;
        if(spec==cfg.Animations.Landing)return body.play("skydive@parachute@","land_bend_knees",length,0);
        return body.play("move_jump",spec==cfg.Animations.Takeoff?"jump_launch_l_to_skydive":"jump_launch_high_r",length,0);
    }
    bool air,charging,fast,landed;
    Time pressed;
    V velocity;
    float fall;
    Timer grace,action,knock,crash,landing;
    Text pending;
    int duration;
    void play(Text spec,int length){
        pending=spec;duration=length;action.set(length);
        if(oneShot(spec,length))pending=nullptr;
    }
    void sonic(bool active){
        if(fast==active)return;
        fast=active;
        post(cfg.Flight.SupersonicPostFx,fast);
        if(fast){
            if(cfg.Flight.SonicBoom){sound("sonic_boom");wave(frame.pos,10,18,4);}
            if(cfg.Flight.SonicCameraShake)shake(.6f);
        }
    }
    void stop(){
        sonic(false);
        if(air&&exists(frame.hero)){
            call(SET_ENTITY_HAS_GRAVITY,frame.hero,1);
            call(SET_ENTITY_ROTATION,frame.hero,0.f,0.f,frame.rotation.z,2,1);
            audio(1);
        }
        phase=Grounded;air=charging=false;velocity={};body.stop();pending=nullptr;action={};
    }
    void touch(float speed){
        stop();phase=Landing;move(frame.hero,{});play(cfg.Animations.Landing,800);landed=true;
        auto& l=cfg.Landing;
        if(speed>=l.ShockwaveMinSpeed&&landing.every(650)){
            wave(frame.pos,l.ShockRadius,l.ShockForce,l.ShockLift,l.ShockExplosionType,l.ShockCameraShake);
            sound("landing_shockwave");
        }
        fall=0;
    }
    void tick(){
        int h=frame.hero;auto& f=cfg.Flight;
        if(call(IS_PED_IN_ANY_VEHICLE,h,0)){stop();fall=0;return;}
        call(DISABLE_CONTROL_ACTION,0,22,1);
        if(pending&&action.busy()&&oneShot(pending,duration)){pending=nullptr;action.set(duration);}
        if(!action.busy())pending=nullptr;
        if(!air){
            float vz=vector(GET_ENTITY_VELOCITY,h).z;
            if(frame.height>1.3f){landed=false;if(-vz>fall)fall=-vz;}
            else if(!landed&&fall>cfg.Landing.ShockwaveMinSpeed)touch(fall);
            else fall=0;
            if(!action.busy()&&frame.height<=1.3f)phase=Grounded;
            if(input.tap[Fly]){pressed=now;charging=true;}
            if(charging&&now-pressed>=Time(cfg.Keys.TapHoldMs)){
                call(SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER,frame.player,1.f);
                phase=Takeoff;air=true;charging=false;landed=false;velocity=up*f.VerticalSpeed;grace.set(450);
                call(SET_ENTITY_HAS_GRAVITY,h,0);play(cfg.Animations.Takeoff,690);
                sound("takeoff");audio(1,"flight_loop",cfg.Sound.FlightVolume);
            }else if(charging&&input.released[Fly]){
                charging=false;
                if(ready(Fly,cfg.Cooldowns.SuperJumpMs)){
                    phase=Jump;play(cfg.Animations.SuperJump,620);sound("super_jump");
                    move(h,up*cfg.Jump.JumpPower+frame.dir*(input.y*cfg.Jump.JumpForward));
                }
            }
            if(!air){
                bool run=input.down[Supersonic]&&input.y>0;
                call(SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER,frame.player,run?clamp(cfg.SuperSpeed.SprintMultiplier,1,1.49f):1.f);
                if(run&&frame.height<1.3f&&!charging){
                    V along=frame.dir;along.z=0;move(h,along.normal()*(cfg.SuperSpeed.SpeedBoost*rate())+up*vz);
                }
                return;
            }
        }
        bool lower=input.down[Descend]||input.down[Land];
        bool descending=velocity.z< -2.f;
        if(!grace.busy()&&((frame.height<1.45f&&(lower||descending))||
           (frame.height<=3.f&&input.tap[Land]&&keys[Land]!=keys[Descend]))){
            touch(-velocity.z);return;
        }
        sonic(input.down[Supersonic]);
        float forward=fast?1.f:input.y;
        V travel=(frame.dir*forward+frame.right*input.x).normal();
        V desired=travel*(fast?f.SupersonicSpeed:f.CruiseSpeed)+up*((input.down[Fly]-lower)*f.VerticalSpeed);
        float smoothing=desired.length()>.1f?f.Acceleration:f.HoverDrag;
        float gain=smoothGain(smoothing,dt);
        velocity=velocity+(desired-velocity)*gain;
        move(h,velocity*rate());
        call(SET_ENTITY_ROTATION,h,forward?frame.rotation.x*f.PitchScale:0.f,
             -input.x*f.BankAngle,frame.rotation.z,2,1);
        if(!action.busy()){
            phase=fast?Boost:forward>0?Cruise:Hover;
            bool ok=fast?body.play(f.SupersonicDict,f.SupersonicAnim,-1,9):
                    forward>0?body.play(f.FlyDict,f.FlyAnim,-1,9):body.play(f.HoverDict,f.HoverAnim,-1,9);
            if(!ok){
                if(phase==Hover)body.play("skydive@parachute@","chute_idle",-1,9);
                else body.play("skydive@freefall","free_forward",-1,9);
            }
        }
        if(f.KnockPedsInFlight&&velocity.length()>f.FlightKnockMinSpeed&&knock.every(85))
            around(frame.pos,f.FlightKnockRadius,1,[&](int e,V d,int){shove(e,velocity*.6f+d.normal()*10);});
        if(fast&&f.FlyThroughDamage&&call(HAS_ENTITY_COLLIDED_WITH_ANYTHING,h)&&crash.every(330))
            boom(frame.pos+frame.dir*1.5f,cfg.Landing.ShockExplosionType);
    }
} flight;
void attach(int e,V offset){
    call(ATTACH_ENTITY_TO_ENTITY,e,frame.hero,0,offset,V{},0,0,0,person(e),2,1,0);
}
void detach(int e){if(exists(e))call(DETACH_ENTITY,e,1,1);}
struct Carry {
    int id;Timer lift,delay;
    bool throwing;
    void drop(){
        if(id){detach(id);hands.stop();}
        id=0;throwing=false;
    }
    void tick(){
        auto& s=cfg.Strength;auto& a=cfg.Animations;
        if(id&&!exists(id))drop();
        if(input.tap[LiftThrow]&&!throwing){
            if(id){
                throwing=true;delay.set(clip(a.Throw).impact);hands.spec(a.Throw,750,48);
            }else{
                float best=s.LiftRange;
                int focused=trace(frame.cam,frame.cam+frame.dir*(best+6)).object;
                around(frame.pos,best,6,[&](int e,V d,int){
                    float distance=focused==e?0:d.length();
                    if(distance<best){best=distance;id=e;}
                });
                if(id){
                    lift.set(clip(a.Lift).impact);hands.spec(a.Lift,850,48);
                    attach(id,{s.CarryOffsetX,s.CarryOffsetY,s.CarryOffsetZ});
                }
            }
        }
        if(!id)return;
        if(throwing){
            if(!delay.busy()){int e=id;drop();move(e,frame.dir*s.ThrowSpeed+up*3);}
        }else if(!lift.busy()){
            Text anim=(input.x||input.y)?(input.down[Supersonic]?a.CarryRun:a.CarryWalk):a.CarryIdle;
            if(*anim)hands.spec(anim);else hands.play(s.CarryDict,s.CarryAnim,-1,49);
        }
    }
} carry;
}
