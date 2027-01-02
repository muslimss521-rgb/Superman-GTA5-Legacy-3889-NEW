#pragma once
namespace BW {
Timer cooldown[Actions];
bool ready(Action a,int delay){
    if(!cfg.Cooldowns.Enabled)return true;
    return cooldown[a].every(delay);
}
void wave(V center,float radius,float power,float lift,int kind=-1,float camera=0,int damage=0){
    around(center,radius,7,[&](int e,V d,int type){
        float falloff=clamp(1-d.length()/clamp(radius,.1f,5000),.15f,1);
        if(damage>0&&!type&&living(e)&&!call(IS_PED_A_PLAYER,e))
            call(APPLY_DAMAGE_TO_PED,e,int(clamp(damage*falloff,0,10000)),0);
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
}
#include "states.hpp"
#include "physics.hpp"
#include "high_speed.hpp"
namespace BW {
// Flight-only toggle. The first tap starts immediately. A possible exit
// waits for both release and the double-tap window, never cutting power
// between two taps or while a sonic pulse is being requested.
struct BoostControl {
    Timer nextShift,nextBack,hold;
    bool active,exitPending,enterSuper,braking,consumeBack;
    void update(State state,bool rising){
        if(!input.back)consumeBack=false;
        if(braking)return;
        if(input.backTap&&active){
            if(nextBack.busy()){
                *this={};braking=consumeBack=true;return;
            }
            nextBack.set(cfg.Keys.TapHoldMs);
        }
        // Include the release sample if the threshold fell between frames.
        if(!rising&&supersonic(state)&&hold.running&&!hold.busy()){
            hold=nextShift={};exitPending=false;
            Fx::events.repeatSonic=true;
        }
        if(exitPending&&!nextShift.busy()&&(!input.down[Supersonic]||input.tap[Supersonic])){
            *this={};
        }
        if(input.tap[Supersonic]){
            if(nextShift.busy()){
                nextShift={};exitPending=false;enterSuper=!supersonic(state);
            }else{
                nextShift.set(cfg.Keys.TapHoldMs);
                exitPending=active;
            }
            active=true;
            if(enterSuper||supersonic(state))hold.set(int(clamp(cfg.SuperBoost.HoldMs,250,5000)));
        }
        if(!input.down[Supersonic])hold={};
    }
};
struct FlightController:FlightPhysics,AnimationStateMachine {
    BoostControl boost;
    bool thrust()const{return cfg.Boost.Toggle?boost.active:input.down[Supersonic]&&input.y>.15f;}
    FlightRotation rotation;
    FlightCamera camera;
    LandingController ground;
    float sprintYaw,sprintCourse;
    bool sprinting,sonicRun;
    float runSpeed;
    Timer runTap;
    HighSpeedMotion motion;
    void resetRun(){
        if(sonicRun)releaseLimit();
        runTap={};sonicRun=sprinting=false;runSpeed=0;
    }
    V pendingVelocity;
    bool pending;
    // Impacts use the original position. Commit one velocity after any correction.
    void finishMotion(bool free){
        if(!pending){motion={};return;}
        pending=false;
        if(free&&sonicRun&&Fx::events.running)
            motion.advance(Fx::events.along*runSpeed,true);
        else if(free&&air&&powered(current)&&thrust()&&!landed)
            motion.advance(pendingVelocity,false);
        else motion={};
        move(frame.hero,pendingVelocity);
        if(air)reportSpeed(pendingVelocity);
    }
    bool air,charging,fast,landed,advancing;
    Time pressed,forwardStart;
    bool launchHeld;
    float launchZ;
    float riseSpeed()const{
        // Follow a cubic height curve with a velocity command, never warp.
        // Saturate on the gap so that even a late update cannot overshoot.
        float seconds=riseDuration();
        float step=clamp(HighSpeedMotion::interval(),.001f,.1f);
        float t=clamp(.001f*age()/seconds,0,1);
        float end=clamp(t+step/seconds,0,1);
        auto ease=[](float u){return u*u*(3.f-2.f*u);};
        float height=anchor-launchZ;
        float speed=height*(ease(end)-ease(t))/step;
        float error=launchZ+height*ease(t)-frame.pos.z;
        float gap=clamp(anchor-frame.pos.z,0,height);
        float cap=clamp(1.7f*height/seconds,0,gap/step);
        return clamp(speed+error*6.f,0,cap);
    }
    void beginRise(){
        launchHeld=input.down[Fly];
        launchZ=frame.pos.z;
        float height=clamp(cfg.Hover.TakeoffHeight,.1f,5.f);
        float contact=cfg.Landing.ContactHeight;
        auto surface=Fx::solidBelow(frame.pos,contact+height+.5f);
        float distance=surface.valid?frame.pos.z-surface.at.z:frame.height;
        // An airborne activation must never pull the hero down to the ground.
        anchor=launchZ+height-clamp(distance-contact,0,height);
        holding=true;
        // Blend out an ordinary walk/run, without inheriting a fall or a sonic sprint.
        V drift={frame.actual.x,frame.actual.y,0};
        velocity=v4Active()?drift.normal()*clamp(drift.length(),0,8):V{};
    }
    Timer grace,landing,secondShift;
    float fall;
    int limitOwner;
    float restoreLimit;
    Timer speedSample;
    State sampleMode;
    bool reported;
    void releaseLimit(){
        if(limitOwner&&exists(limitOwner))call(SET_ENTITY_MAX_SPEED,limitOwner,restoreLimit);
        limitOwner=0;
        speedSample={};reported=false;
    }
    void applyVelocity(V command){
        float speed=command.length();
        float base=clamp(cfg.Flight.GroundMaxSpeedMps,0,2000);
        if(base>0&&(speed>base||powered(current))){
            // Reapply before SET_ENTITY_VELOCITY: the game can refresh ped limits.
            if(!limitOwner){limitOwner=frame.hero;restoreLimit=base;}
            call(SET_ENTITY_MAX_SPEED,limitOwner,clamp(speed*1.10f+2.f,base,4000.f));
        }else if(limitOwner)releaseLimit();
        pendingVelocity=command;pending=true;
    }
    void reportSpeed(V command){
        float speed=command.length();
        State mode=fast?S::SuperBoost:powered(current)?S::Boost:S::Grounded;
        if(mode!=sampleMode){
            sampleMode=mode;speedSample.set(1800);reported=false;
        }else if(mode!=S::Grounded&&!reported&&speedSample.running&&!speedSample.busy()){
            char detail[144];
            sprintf(detail,"%s command=%.1f measured=%.1f km/h",title(mode),speed*3.6f,frame.speedKmh);
            logLine("Flight speed",detail);
            if(speed>155&&frame.speedKmh<speed*3.f)
                logLine("BW38 speed below command", "Check steady flight, collisions and other speed limits");
            reported=true;
        }
    }
    float speedScale()const{return clamp(cfg.Flight.SpeedMultiplier,.1f,5.f);}
    bool ownsBody()const{return air||landingState(current)||current==S::TakeOff;}
    bool protectedAction()const{return ownsBody()&&priority>=85;}
    void guardFlight()const{
        if(!air)return;
        // Reset flags expire each frame. Never edit inventory or persistent ped config.
        constexpr int disableParachuting=217, disableHeadSolver=135, disableBodyLookSolver=186;
        // The airborne event precedes GTA's choice of ordinary fall vs skydive.
        constexpr int suppressInAirEvent=150;
        call(SET_PED_RESET_FLAG,frame.hero,suppressInAirEvent,1);
        call(SET_PED_RESET_FLAG,frame.hero,disableParachuting,1);
        call(SET_PED_RESET_FLAG,frame.hero,disableHeadSolver,1);
        call(SET_PED_RESET_FLAG,frame.hero,disableBodyLookSolver,1);
        call(DISABLE_CONTROL_ACTION,0,144,1); // parachute deploy
        call(DISABLE_CONTROL_ACTION,0,145,1); // parachute detach
    }
    Time superStart;
    float climbSeconds;
    float hyperTarget(float normal,float zDir,bool ascending){
        const auto& c=cfg.SuperBoost;
        if(!ascending||!fast||zDir<clamp(c.HyperUpMinZ,0,1)||c.HyperUpMaxMps<=0){
            climbSeconds=0;return normal;
        }
        climbSeconds=clamp(climbSeconds+dt,0,3600);
        float target=clamp(c.HyperUpBaseMps,0,3000)+climbSeconds*clamp(c.HyperUpRampMps2,0,3000);
        return clamp(target,normal,clamp(c.HyperUpMaxMps,normal,3000));
    }
    float superTarget()const{
        float limit=clamp(cfg.SuperBoost.SpeedKmh,1,7200);
        float step=clamp(cfg.SuperBoost.StepKmh,0,7200);
        if(!step||cfg.Boost.SpeedKmh<=0)return limit;
        Time interval=Time(clamp(cfg.SuperBoost.StepIntervalMs,100,5000));
        return clamp(cfg.Boost.SpeedKmh+step*(1+(now-superStart)/interval),1,limit);
    }
    void sonic(bool active){
        if(fast==active)return;
        fast=active;climbSeconds=0;
        if(active)superStart=now;
        if(!is(cfg.Flight.SupersonicPostFx,"RaceTurbo"))post(cfg.Flight.SupersonicPostFx,fast);

    }
    void restore(){
        pending=false;
        releaseLimit();
        sonic(false);
        if(air&&exists(frame.hero)){
            call(SET_ENTITY_HAS_GRAVITY,frame.hero,1);
            call(SET_ENTITY_ROTATION,frame.hero,0.f,0.f,rotation.yaw,2,1);
            audio(1);
        }
        resetRun();motion={};
        air=charging=advancing=holding=launchHeld=false;
        velocity={};camera={};ground={};secondShift={};boost={};fall=0;
    }
    void stop(){
        restore();
        request(S::Disabled);
    }
    void start(){
        entered=now; // lift clock starts with the accepted task, even after a streaming delay
        resetRun();motion={};Fx::events.launch=true;
        air=true;charging=landed=false;rotation.start();
        call(SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER,frame.player,1.f);
        call(SET_ENTITY_HAS_GRAVITY,frame.hero,0);
        beginRise();grace.set(cfg.Flight.TakeoffGraceMs);
        if(cfg.Effects.TakeoffSound)sound("takeoff");
        audio(1,"flight_loop",0.f);
    }
    void touch(float speed,bool super=false){
        auto& l=cfg.Landing;
        bool hard=Impact::hard(speed);
        S target=super?S::LandingSuperBoost:hard?S::LandingHard:S::LandingSoft;
        auto normal=clip(cfg.Animations.Landing);
        Text dict=super?cfg.Flight.HoverDict:normal.dict;
        // Only Ctrl reaches touch() in flight. X uses SoftTouchdown.
        if(Text pose=v4LandingPose(dict,air))request(target,pose,false,v4Dict);
        else request(target,super?"superboost_to_land":normal.name,false,dict);
        if(current!=target)return;
        if(cfg.Debug.LogTransitions&&!skipped)logLine("Landing clip",animations.main.name);
        boost={};
        if(air){
            Fx::events.contact={hard?Fx::Landing::Hard:Fx::Landing::Normal,ground.support,speed,ground.incoming};
        }else if(hard&&!landing.busy()){
            // A fall after a jump can also end in a knee landing. Never
            // reuse the previous flight's support or mark an unconfirmed floor.
            auto floor=Fx::solidBelow(frame.pos,cfg.Landing.ContactHeight+.35f);
            if(floor.valid)Fx::events.contact={Fx::Landing::Hard,floor,speed,up*(-speed)};
        }
        releaseLimit();landed=true;fall=0;sonic(false);velocity={};move(frame.hero,{});
        if(hard&&(air||!landing.busy())){
            landing.set(650);
            if(Impact::installed())return; // contact is consumed once by LandingImpact
            float power=clamp((speed-l.ShockwaveMinSpeed)/clamp(cfg.Effects.LandingFullSpeed-l.ShockwaveMinSpeed,1,10000),0,1);
            float strength=.5f+.5f*power;
            wave(frame.pos,l.ShockRadius,l.ShockForce*strength,l.ShockLift*strength,-1,
                 l.ShockCameraShake*strength,int(cfg.Effects.LandingDamage*strength));
            sound("landing_shockwave");
        }
    }
    void finishLanding(){
        if(air)rotation.update(current,0,0);
        if(!complete())return;
        if(v4Active()&&impactPose(current)){
            if(request(S::Grounded))restore();
        }
        else if(current==S::LandingSuperBoost)request(S::LandingRecovery,"recover");
        else if(current!=S::LandingRecovery)request(S::LandingRecovery);
        else{restore();request(S::Grounded);}
    }
    void onGround(){
        int h=frame.hero;
        if(current==S::TakeOff){
            // Do not advance the height curve under a ground locomotion task.
            // AnimationManager handles rejected or interrupted tasks without a blocking wait.
            if(animations.main.playing)start();
            return;
        }
        float vz=vector(GET_ENTITY_VELOCITY,h).z;
        if(frame.height>1.3f||(Impact::installed()&&call(Impact::isInAir,h))){
            landed=false;if(-vz>fall)fall=-vz;
        }
        else if(!landed&&Impact::hard(fall)){touch(fall);return;}
        else fall=0;
        if(current==S::Jump&&complete())request(S::Grounded);
        if(input.tap[Fly]){
            pressed=now;charging=true;
            bool modern=is(cfg.Flight.HoverDict,originalDict)&&call(DOES_ANIM_DICT_EXIST,v4Dict);
            request(S::Charge,modern?nullptr:"charge");
        }
        if(charging&&input.down[Fly]){
            bool idle=hasIdle();
            int hold=idle?cfg.Hover.TakeoffHoldMs:cfg.Keys.TapHoldMs;
            if(now-pressed>=Time(clamp(hold,0,2000))){
                bool accepted=idle?request(S::TakeOff,cfg.Flight.HoverAnim,true):
                                   one(S::TakeOff,cfg.Animations.Takeoff);
                if(accepted){
                    charging=false;
                    if(!idle||animations.main.active())start();
                    return;
                }
            }
        }
        if(charging&&input.released[Fly]){
            charging=false;
            if(ready(Fly,cfg.Cooldowns.SuperJumpMs)){
                one(S::Jump,cfg.Animations.SuperJump);sound("super_jump");
                move(h,up*cfg.Jump.JumpPower+frame.dir*(input.y*cfg.Jump.JumpForward));
            }else request(S::Grounded);
        }
        bool eligible=input.y>.15f&&frame.height<1.3f&&!charging&&current==S::Grounded;
        bool run=eligible&&input.down[Supersonic];
        if(!eligible)runTap={};
        if(run&&input.tap[Supersonic]){
            if(runTap.busy()){sonicRun=true;runTap={};}
            else runTap.set(cfg.Keys.TapHoldMs);
        }
        call(SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER,frame.player,run?clamp(cfg.SuperSpeed.SprintMultiplier,1,1.49f):1.f);
        if(run){
            float target=wrap(frame.rotation.z-45.f*input.x);
            bool sprintingBefore=sprinting;
            if(!sprinting)sprintCourse=sprintYaw=real(GET_ENTITY_HEADING,h);
            sprinting=true;
            auto& r=cfg.FlightRotation;
            sprintYaw=smoothCourse(sprintYaw,sprintCourse,target,r.YawRate*1.65f,r.YawResponse*2.f);
            float heading=sprintYaw;
            V along=course(heading);
            call(SET_ENTITY_HEADING,h,heading);
            Fx::events.running=true;Fx::events.along=along;
            float base=cfg.SuperSpeed.SpeedBoost;
            if(sonicRun){
                float targetSpeed=clamp(cfg.SuperSpeed.SonicRunKmh,1,3600)/3.6f;
                if(!sprintingBefore)runSpeed=base;
                runSpeed+=(targetSpeed-runSpeed)*smoothGain(.15f,dt);
                applyVelocity(along*(runSpeed*rate())+up*vz);
            }else{
                runSpeed=base;
                move(h,along*(base*rate())+up*vz);
            }
        }else{
            if(sonicRun){
                releaseLimit();
                if(!charging&&frame.height<1.3f&&current==S::Grounded)
                    move(h,up*vz+course(sprintYaw)*(input.y>.15f?5.f:0.f));
            }
            sonicRun=sprinting=false;runSpeed=0;
        }
    }
    bool turnAround(S target){
        if(!v4Active()||!call(HAS_ANIM_DICT_LOADED,v4Dict))return false;
        if(reversing())return !complete();
        float delta=wrap(frame.rotation.z-rotation.yaw);
        if(fabs(delta)<150||fabs(camera.pitch)>45||animations.main.age()<cfg.Animation.DirectionHoldMs)return false;
        Text turn=reversalClip(target,delta>0);
        return real(GET_ANIM_DURATION,v4Dict,turn)>0&&request(target,turn,false,v4Dict);
    }
    void hover(float x,float y,float z){
        if(fabs(y)<=.15f&&hovering(current)&&turnAround(current))return;
        if(z)request(z>0?S::HoverUp:S::HoverDown,z>0?"hover_up":"hover_down",true);
        else if(x&&(fabs(x)>=fabs(y)))request(x>0?S::HoverRight:S::HoverLeft,x>0?"hover_right":"hover_left",true);
        else if(y)request(y>0?S::HoverForward:S::HoverBackward,y>0?"hover_forward":"hover_back",true);
        else request(S::HoverIdle,cfg.Flight.HoverAnim,true);
    }
    void fly(int mode,float x,float angle){
        float t=cfg.Animation.DirectionThreshold;
        bool verticalKey=(input.down[Fly]&&!launchHeld)||input.down[Descend]||input.down[Land];
        float steep=call(HAS_ANIM_DICT_LOADED,v4Dict)?(verticalKey?60.f:91.f):15.f;
        int direction=x< -t?1:x>t?2:angle>steep?3:angle< -steep?4:0;
        Text poses[][5]={{cfg.Flight.FlyAnim,"flight_left","flight_right","flight_climb","flight_dive"},
                        {"boost","boost_left","boost_right","boost_climb","boost_dive"},
                        {cfg.Flight.SupersonicAnim,"superboost_left","superboost_right","superboost_climb","superboost_dive"}};
        S statesByDirection[]={S::FlightNormal,S::FlightTurnLeft,S::FlightTurnRight,S::FlightAscend,S::FlightDescend};
        if(mode!=0&&(cruising(current)||current==S::Boost||current==S::SuperBoost)&&
           mode==(supersonic(current)?2:powered(current)?1:0)&&turnAround(current))return;
        Text dict=mode==2?cfg.Flight.SupersonicDict:cfg.Flight.FlyDict;
        request(mode==2?S::SuperBoost:mode==1?S::Boost:statesByDirection[direction],poses[mode][direction],true,dict);
    }
    void v4Motion(bool shift,bool cruise,bool brake,float side,float y,float z){
        if(brake){
            if(current!=S::Brake)request(S::Brake,supersonic(current)?"superboost_brake":"flight_brake");
            return;
        }
        if(shift){
            if(!powered(current)){request(S::BoostStart,"boost_in",true);return;}
            if((current==S::BoostStart||current==S::SuperBoostStart)&&!complete())return;
            fly(supersonic(current)?2:1,side,camera.pitch);return;
        }
        if(powered(current)){
            request(S::BoostExit,"boost_out");return;
        }
        if(current==S::BoostExit&&!complete())return;
        if(cruise)fly(0,side,camera.pitch);
        else hover(side,y,z);
    }
    void locomotion(bool shift,bool cruise,bool brake,float x,float y,float z){
        bool useV4=call(HAS_ANIM_DICT_LOADED,v4Dict)&&is(cfg.Flight.HoverDict,originalDict)&&
                   is(cfg.Flight.FlyDict,originalDict)&&is(cfg.Flight.SupersonicDict,originalDict);
        if(shift&&cfg.Boost.Toggle&&boost.enterSuper){
            if(request(S::SuperBoostStart,"superboost_in",useV4))boost.enterSuper=false;
            return;
        }
        // In hold mode both presses must occur during one continuous forward input.
        if(shift&&!cfg.Boost.Toggle&&input.tap[Supersonic]){
            if(secondShift.busy()){
                secondShift={};
                request(S::SuperBoostStart,"superboost_in",useV4);
                return;
            }
            secondShift.set(cfg.Keys.TapHoldMs);
        }
        if(useV4){
            v4Motion(shift,cruise,brake,x,y,z);return;
        }
        if(current==S::Brake){
            if(complete())request(S::AirStop);
            return;
        }
        if(current==S::AirStop&&age()<cfg.Animation.AirStopMs)return;
        if(current==S::BoostExit){
            if(!complete())return;
            if(exitLevel==2){
                exitLevel=1;
                if(!shift){request(S::BoostExit,"boost_out");return;}
            }
            if(!shift&&!cruise){request(S::Brake,"flight_brake");return;}
            fly(shift?1:0,x,camera.pitch);return;
        }
        if(powered(current)&&!shift&&!brake){
            exitLevel=supersonic(current)?2:1;
            request(S::BoostExit,exitLevel==2?"superboost_out":"boost_out");return;
        }
        if((brake||(!shift&&!cruise))&&(powered(current)||cruising(current))){
            request(S::Brake,supersonic(current)?"superboost_brake":powered(current)?"boost_brake":"flight_brake");return;
        }
        if(shift){
            if(hovering(current)||current==S::AirStop){request(S::FlightStart,"hover_to_flight");return;}
            if(current==S::FlightStart&&!complete())return;
            if(!powered(current)){request(S::BoostStart,"boost_in");return;}
            if((current==S::BoostStart||current==S::SuperBoostStart)&&!complete())return;
            fly(supersonic(current)?2:1,x,camera.pitch);
        }else if(cruise){
            if(!cruising(current)){request(S::FlightStart,"hover_to_flight");return;}
            if(current!=S::FlightStart||complete())fly(0,x,camera.pitch);
        }else hover(x,y,z);
    }
    void softDescent(){
        int h=frame.hero;
        if(current!=S::SoftDescent){
            if(!request(S::SoftDescent,cfg.Flight.HoverAnim,true))return;
            velocity={};holding=false;ground.incoming={};
        }
        ground.scan(velocity,true);
        if(ground.contact()){
            // Relinquish flight physics immediately, even if the ground clip is unavailable.
            Fx::events.contact={Fx::Landing::Soft,ground.support,clamp(-ground.incoming.z,0,10000),ground.incoming};
            move(h,{});landed=true;
            if(!one(S::SoftTouchdown,cfg.Animations.Landing))request(S::Disabled);
            restore();
            return;
        }
        ground.incoming=up*(-ground.softSpeed(-velocity.z));
        velocity=ground.landingStep(ground.incoming);
        move(h,velocity);rotation.update(current,0,0);
    }
    void tick(){
        int h=frame.hero;auto& f=cfg.Flight;
        if(input.y<=.15f||!air||landingState(current))secondShift={};
        if(!air||!cfg.Boost.Toggle)boost={};
        if(call(IS_PED_IN_ANY_VEHICLE,h,0)){
            if(current!=S::Disabled)stop();
            return;
        }
        if(current==S::Disabled||current==S::SpecialAction)request(S::Grounded);
        OnUpdate(air);
        if(current==S::Disabled){restore();return;}
        call(DISABLE_CONTROL_ACTION,0,22,1);
        if(current==S::SoftTouchdown){
            if(complete())request(S::Grounded);
            return;
        }
        if(landingState(current)&&current!=S::LandingPrepare&&current!=S::SoftDescent){
            finishLanding();return;
        }
        if(!air){
            onGround();
            if(!air)return;
        }
        for(int axis=30;axis<=31;++axis)call(DISABLE_CONTROL_ACTION,0,axis,1);
        call(DISABLE_CONTROL_ACTION,0,21,1);
        if(!input.down[Fly])launchHeld=false;
        // During the initial metre only Z belongs to the rise controller.
        // On completion flow straight into hover or travel without stopping XY.
        bool rising=current==S::TakeOff&&!complete();
        if(current==S::TakeOff&&!rising){
            velocity.z=0;
            if(!input.x&&!input.y)request(S::HoverIdle,cfg.Flight.HoverAnim,true);
        }
        bool ascend=!rising&&input.down[Fly]&&!launchHeld;
        bool lower=!rising&&(input.down[Descend]||input.down[Land]);
        bool canLand=!rising&&!ascend&&!grace.busy()&&
                     current!=S::Interrupted&&current!=S::Recovery;
        bool soft=canLand&&input.down[SoftLand]&&!lower&&!input.x&&!input.y&&!input.down[Supersonic];
        if(soft&&(current==S::HoverIdle||current==S::SoftDescent)){
            softDescent();return;
        }
        if(current==S::SoftDescent){
            // Re-anchor here, never pull the player back to the original hover height.
            velocity={};holding=false;move(h,{});
            request(S::HoverIdle,cfg.Flight.HoverAnim,true);
            return;
        }
        bool manual=canLand&&input.down[Land];
        if(!rising)ground.scan(velocity*rate(),lower);
        if(manual){
            if(current!=S::LandingPrepare){
                float speed=velocity.length();
                ground.approach=speed>.5f?speed:clamp(cfg.Landing.ApproachSpeed,1,100);
                if(ground.contact()){
                    ground.incoming=velocity*rate();
                    touch(clamp(-ground.incoming.z,0,10000),fast);return;
                }
                Text pose=fast?"superboost_dive":powered(current)?"boost_dive":
                          hovering(current)?"hover_down":"flight_dive";
                if(!request(S::LandingPrepare,pose,true))return;
                holding=false;
            }
            if(ground.contact()){
                touch(clamp(-ground.incoming.z,0,10000),fast);return;
            }
            float angle=0;
            ground.incoming=ground.approachVelocity(angle)*rate();
            velocity=ground.landingStep(ground.incoming)*(1.f/rate());
            applyVelocity(velocity*rate());
            rotation.update(current,0,angle);
            return;
        }
        if(current==S::LandingPrepare){
            // Resume the selected mode without retriggering an entry animation.
            S resume=previous;
            if(resume==S::SuperBoostStart)resume=S::SuperBoost;
            if(resume==S::BoostStart)resume=S::Boost;
            request(resume);
            camera.pitch=frame.rotation.x;
        }
        if(cfg.Boost.Toggle){
            if(boost.braking&&current==S::Brake&&complete())boost.braking=false;
            boost.update(current,rising);
        }
        float x=input.x,y=input.y,z=float(ascend-lower);
        if(boost.consumeBack&&y<0)y=0;
        if(boost.active&&!rising)y=1;
        if(boost.braking)x=y=z=0;
        // Keep braking after the first frame changes the state to Brake.
        // Otherwise V4 can apply almost all of the boost speed in reverse.
        bool brake=boost.braking||(y<-.15f&&(powered(current)||cruising(current)||current==S::BoostExit||
                              (current==S::Brake&&!complete())));
        bool shift=!rising&&thrust();
        if(y>.15f&&!advancing)forwardStart=now;
        advancing=y>.15f;
        bool cruise=!rising&&advancing&&now-forwardStart>=Time(cfg.Hover.ForwardHoldMs);
        bool coast=!cfg.Boost.Toggle&&!shift&&secondShift.busy()&&y>.15f&&!z&&!brake;
        bool slowMode=!shift&&!cruise&&!coast;
        V aim=camera.forward(z,slowMode);
        float side=camera.steering(x);
        if(!rising)locomotion(shift,cruise,brake,side,y,z);
        sonic(supersonic(current));
        bool stopping=brake||current==S::Brake||current==S::AirStop;
        // S opposes camera pitch as well as heading. Keep manual lift separate.
        bool reverse=y<-.15f&&!stopping&&!z&&(rising||hovering(current));
        V travel=aim*(shift?1.f:y)+frame.right*x;
        if(travel.length()>1)travel=travel.normal();
        float speedLimit=slowMode?cfg.Hover.Speed:fast?f.SupersonicSpeed*clamp(cfg.SuperBoost.SpeedScale,.1f,5.f):
            current==S::BoostStart||current==S::Boost?cfg.Boost.Speed:f.CruiseSpeed;
        float kmh=fast?cfg.SuperBoost.SpeedKmh:powered(current)?cfg.Boost.SpeedKmh:0.f;
        if(kmh>0&&!slowMode)speedLimit=(fast?superTarget():clamp(kmh,1,7200))/(3.6f*speedScale());
        if(slowMode){
            float special=y<-.15f?cfg.Hover.BackwardMps:fabs(x)>.15f?cfg.Hover.SideMps:0.f;
            if(special>0)speedLimit=clamp(special,1,200)/speedScale();
        }
        rotation.update(current,x,camera.pitch,y>.15f?-45.f*x:0);
        if(reverse){
            float pitch=rising?0:camera.pitch*rad;
            V facing=course(rotation.yaw);
            travel=(facing*cosine(pitch)+up*sine(pitch))*y+cross(facing,up)*x;
            if(travel.length()>1)travel=travel.normal();
        }else if(y>.15f&&!stopping){
            float flat=V{travel.x,travel.y,0}.length();
            travel=course(rotation.yaw)*flat+up*travel.z;
        }
        V desired=travel*speedLimit;
        bool followPitch=reverse&&fabs(camera.pitch)>.1f;
        if(slowMode&&!followPitch)desired.z=z>0&&cfg.Hover.UpMps>0?
            clamp(cfg.Hover.UpMps,1,200)/speedScale():z*f.VerticalSpeed;
        float normal=desired.length()*speedScale();
        float climb=hyperTarget(normal,travel.z,z>0&&shift&&!stopping);
        if(climb>normal&&normal>0)desired=desired*(climb/normal);
        // A brief release between Shift taps must not pull the speed down to cruise.
        if(coast&&!stopping&&travel.length()>.01f){
            float carry=velocity.length()/speedScale();
            if(carry>desired.length())desired=travel.normal()*carry;
        }
        if(stopping)desired={};
        float gain=stopping?f.BrakeDrag:desired.length()<.01f?f.HoverDrag:
                   fast?clamp(cfg.SuperBoost.Acceleration*1.6f,.001f,.99f):shift?cfg.Boost.Acceleration:
                   f.Acceleration*(slowMode?1.f:.8f);
        if(rising){
            // Preserve the launch anchor and the live clip. Horizontal
            // acceleration cannot feed into the timed height curve.
            velocity.z=0;
            desired.z=0;
            accelerate(desired*speedScale(),gain);
            velocity.z=riseSpeed();
            move(h,velocity);
            return;
        }
        integrate(desired*speedScale(),gain,slowMode&&!followPitch&&!z&&!stopping);
        V stepVelocity=velocity*rate();
        if(ground.valid&&stepVelocity.z<0&&!grace.busy()){
            float gap=clamp(ground.distance-cfg.Landing.ContactHeight,0,10000);
            if(-stepVelocity.z*dt>gap){
                // Constrain the last frame only. Preserve the incoming velocity
                // for impact classification and never brake horizontal motion.
                stepVelocity.z=-gap/dt;
                velocity.z=stepVelocity.z/rate();
            }
        }
        applyVelocity(stepVelocity);
    }
} flight;
void attach(int e,V offset){
    call(ATTACH_ENTITY_TO_ENTITY,e,frame.hero,0,offset,V{},0,0,0,person(e),2,1,0);
}
void detach(int e){if(exists(e))call(DETACH_ENTITY,e,1,1);}
struct Carry {
    int id;Timer lift,delay;
    bool throwing;
    int projectile,projectileModel;
    Timer tracking;
    void thrownContact(){
        if(!projectile)return;
        if(!tracking.busy()||!exists(projectile)||call(GET_ENTITY_MODEL,projectile)!=projectileModel){
            projectile=0;return;
        }
        if(!call(HAS_ENTITY_COLLIDED_WITH_ANYTHING,projectile))return;
        int e=projectile;projectile=0;
        V p=where(e);
        if(person(e)&&living(e))call(APPLY_DAMAGE_TO_PED,e,300,0);
        Fx::powerFx("bw_pressure",p,1);
        around(p,3,3,[&](int other,V,int type){
            if(other==e||!call(0x17FFC1B2BA35A494ULL,e,other))return;
            if(!type&&!call(IS_PED_A_PLAYER,other))call(APPLY_DAMAGE_TO_PED,other,400,0);
            else if(type==1)call(SET_VEHICLE_DAMAGE,other,vector(GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS,other,p),600.f,90.f,1);
        });
    }
    void drop(){
        if(id){detach(id);animations.clearUpper(Layer::Carry);}
        id=0;throwing=false;
    }
    void tick(){
        auto& s=cfg.Strength;auto& a=cfg.Animations;
        thrownContact();
        if(id&&!exists(id))drop();
        if(input.tap[LiftThrow]&&!throwing){
            if(id){
                throwing=true;delay.set(clip(a.Throw).impact);animations.spec(Layer::Carry,a.Throw,750);
            }else{
                float best=s.LiftRange;
                int focused=trace(frame.cam,frame.cam+frame.dir*(best+6)).object;
                // Keep vehicle/prop fallback. Only a directly targeted NPC can be picked up.
                if(focused&&focused!=frame.hero&&person(focused)&&living(focused)&&
                   !call(IS_PED_A_PLAYER,focused)&&!call(IS_PED_IN_ANY_VEHICLE,focused,0)&&
                   !call(IS_ENTITY_A_MISSION_ENTITY,focused)&&(where(focused)-frame.pos).length()<=best)
                    id=focused;
                if(!id)around(frame.pos,best,6,[&](int e,V d,int){
                    float distance=focused==e?0:d.length();
                    if(distance<best){best=distance;id=e;}
                });
                if(id){
                    projectile=0;
                    lift.set(clip(a.Lift).impact);animations.spec(Layer::Carry,a.Lift,850);
                    attach(id,{s.CarryOffsetX,s.CarryOffsetY,s.CarryOffsetZ});
                }
            }
        }
        if(!id)return;
        if(throwing){
            if(!delay.busy()){
                int e=id;drop();
                if(person(e))call(SET_PED_TO_RAGDOLL,e,1200,1600,0,0,0,0);
                move(e,frame.dir*s.ThrowSpeed+up*3);
                projectile=e;projectileModel=call(GET_ENTITY_MODEL,e);tracking.set(3000);
            }
        }else if(!lift.busy()){
            Text anim=(input.x||input.y)?(input.down[Supersonic]?a.CarryRun:a.CarryWalk):a.CarryIdle;
            if(*anim)animations.spec(Layer::Carry,anim);else animations.secondary(Layer::Carry,s.CarryDict,s.CarryAnim);
        }
    }
} carry;
}
