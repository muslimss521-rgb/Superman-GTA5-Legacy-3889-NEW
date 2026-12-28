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
    bool accelerating,advancing,colliding,recovering,finishLanding;
    Time forwardStart,boostStart;
    float pitch,bank;
    Text hoverPose(float x,float y,float z){
        if(z)return z>0?"hover_up":"hover_down";
        if(fabs(x)>fabs(y))return x>0?"hover_right":"hover_left";
        return y>0?"hover_forward":y<0?"hover_back":nullptr;
    }
    Text directional(Phase mode,bool supersonic,float x,float z,bool brake){
        bool boost=mode==Boost;
        if(brake)return supersonic?"superboost_brake":boost?"boost_brake":"flight_brake";
        if(x<-.2f)return supersonic?"superboost_left":boost?"boost_left":"flight_left";
        if(x>.2f)return supersonic?"superboost_right":boost?"boost_right":"flight_right";
        if(z>.3f)return supersonic?"superboost_climb":boost?"boost_climb":"flight_climb";
        if(z<-.3f)return supersonic?"superboost_dive":boost?"boost_dive":"flight_dive";
        return boost&&!supersonic?"boost":nullptr;
    }
    bool transition(Text name,int ms){
        if(!is(cfg.Flight.HoverDict,"gtaxdev@flight")||!body.play("gtaxdev@flight",name,ms,0))return false;
        pending=nullptr;action.set(ms);return true;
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
        accelerating=advancing=colliding=recovering=finishLanding=false;pitch=bank=0;
        phase=Grounded;air=charging=false;velocity={};body.stop();pending=nullptr;action={};
    }
    void touch(float speed){
        bool fromSuper=fast;
        stop();phase=Landing;move(frame.hero,{});landed=true;
        finishLanding=fromSuper&&transition("superboost_to_land",260);
        if(!finishLanding)play(cfg.Animations.Landing,800);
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
        if(finishLanding&&!action.busy()){
            finishLanding=false;play(cfg.Animations.Landing,800);
        }
        if(!air){
            float vz=vector(GET_ENTITY_VELOCITY,h).z;
            if(frame.height>1.3f){landed=false;if(-vz>fall)fall=-vz;}
            else if(!landed&&fall>cfg.Landing.ShockwaveMinSpeed)touch(fall);
            else fall=0;
            if(!action.busy()&&frame.height<=1.3f)phase=Grounded;
            if(input.tap[Fly]){
                pressed=now;charging=true;finishLanding=false;
                transition("charge",cfg.Keys.TapHoldMs);
            }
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
        for(int axis=30;axis<=31;++axis)call(DISABLE_CONTROL_ACTION,0,axis,1);
        call(DISABLE_CONTROL_ACTION,0,21,1);
        bool lower=input.down[Descend]||input.down[Land];
        if(!grace.busy()&&((frame.height<1.45f&&(lower||velocity.z< -4.f))||
           (frame.height<=3.f&&input.tap[Land]&&keys[Land]!=keys[Descend]))){
            touch(-velocity.z);return;
        }
        bool contact=call(HAS_ENTITY_COLLIDED_WITH_ANYTHING,h);
        float speed=velocity.length();
        if(contact&&!colliding&&!grace.busy()&&speed>25.f&&
           vector(GET_ENTITY_VELOCITY,h).length()<speed*.45f&&crash.every(700)){
            if(f.FlyThroughDamage)wave(frame.pos,3.f,12.f,2.f);
            transition("impact",180);recovering=true;
            velocity={};sonic(false);phase=Hover;accelerating=advancing=false;
        }
        colliding=contact;
        if(recovering&&!action.busy()){
            recovering=false;transition("recover",260);
        }
        bool blocked=recovering|| (contact&&crash.busy());
        float x=blocked?0.f:input.x,y=blocked?0.f:input.y;
        float z=blocked?0.f:float(input.down[Fly]-lower);
        bool brake=y<-.15f&&(phase==Boost||phase==Cruise||speed>22.f||input.down[Supersonic]);
        bool shift=!blocked&&input.down[Supersonic]&&!brake;
        if(shift&&!accelerating)boostStart=now;
        if(y>.15f&&!advancing)forwardStart=now;
        accelerating=shift;advancing=y>.15f;
        bool super=shift&&now-boostStart>=650;
        Phase next=shift?Boost:advancing&&now-forwardStart>=160?Cruise:Hover;
        bool takeoff=phase==Takeoff&&action.busy();
        if(!takeoff&&!blocked){
            if(brake&&phase!=Hover)transition(directional(phase,fast,0,0,true),300);
            else if(super&&!fast)transition("superboost_in",210);
            else if(shift&&phase!=Boost)transition("boost_in",190);
            else if(!shift&&phase==Boost)transition(fast?"superboost_out":"boost_out",260);
            else if(next==Cruise&&phase==Hover)transition("hover_to_flight",240);
            else if(next==Hover&&phase==Cruise)transition("flight_brake",250);
            phase=next;sonic(super);
        }
        float forward=brake?0.f:shift?1.f:y;
        V flat{-frame.right.y,frame.right.x,0};
        float angle=clamp(frame.rotation.x,-65.f,65.f);
        if(fabs(angle)<5.f||z||next==Hover)angle=0;
        V aim=flat*cosine(angle*rad)+up*sine(angle*rad);
        V travel=aim*forward+frame.right*x;
        if(travel.length()>1)travel=travel.normal();
        float pace=next==Hover?f.CruiseSpeed*.45f:next==Cruise?f.CruiseSpeed:
            super?f.SupersonicSpeed:(f.SupersonicSpeed+f.CruiseSpeed)*.5f;
        V desired=travel*pace+up*(z*f.VerticalSpeed);
        float smoothing=brake?.22f:desired.length()>.1f?f.Acceleration:f.HoverDrag;
        velocity=velocity+(desired-velocity)*smoothGain(smoothing,dt);
        move(h,velocity*rate());
        float tilt=smoothGain(.13f,dt);
        pitch+=(clamp(angle*f.PitchScale,-40,40)-pitch)*tilt;
        bank+=(-x*clamp(f.BankAngle,0,35)-bank)*tilt;
        call(SET_ENTITY_ROTATION,h,pitch,bank,frame.rotation.z,2,1);
        if(!action.busy()){
            float vertical=z?z:angle/45.f;
            Text dict=phase==Hover?f.HoverDict:fast?f.SupersonicDict:f.FlyDict;
            Text base=phase==Hover?f.HoverAnim:fast?f.SupersonicAnim:f.FlyAnim;
            Text pose=phase==Hover?hoverPose(x,y,z):directional(phase,fast,x,vertical,false);
            if(!(pose&&is(dict,"gtaxdev@flight")&&body.play(dict,pose,-1,9))&&!body.play(dict,base,-1,9)){
                if(phase==Hover)body.play("skydive@parachute@","chute_idle",-1,9);
                else body.play("skydive@freefall","free_forward",-1,9);
            }
        }
        if(f.KnockPedsInFlight&&velocity.length()>f.FlightKnockMinSpeed&&knock.every(85))
            around(frame.pos,f.FlightKnockRadius,1,[&](int e,V d,int){shove(e,velocity*.6f+d.normal()*10);});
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
