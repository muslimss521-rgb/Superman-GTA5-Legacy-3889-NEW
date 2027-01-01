#pragma once
namespace BW {
#define BW_STATES(X) \
 X(Grounded,10) X(Charge,80) X(Jump,80) X(TakeOff,85) \
 X(HoverIdle,30) X(HoverForward,40) X(HoverBackward,40) X(HoverLeft,40) X(HoverRight,40) X(HoverUp,40) X(HoverDown,40) \
 X(FlightStart,50) X(FlightNormal,50) X(FlightTurnLeft,50) X(FlightTurnRight,50) X(FlightAscend,50) X(FlightDescend,50) \
 X(BoostStart,60) X(Boost,60) X(SuperBoostStart,70) X(SuperBoost,70) X(BoostExit,60) X(Brake,55) X(AirStop,55) \
 X(SoftDescent,90) X(SoftTouchdown,90) X(LandingPrepare,90) X(LandingSoft,90) X(LandingHard,90) X(LandingSuperBoost,90) X(LandingRecovery,90) \
 X(Interrupted,95) X(Recovery,95) X(SpecialAction,80) X(Disabled,100)
#define BW_ID(n,p) n,
enum class State { BW_STATES(BW_ID) };
#undef BW_ID
#define BW_INFO(n,p) {#n,p},
constexpr struct StateInfo {Text name;int priority;} states[]={BW_STATES(BW_INFO)};
#undef BW_INFO
#undef BW_STATES
Text title(State s){return states[int(s)].name;}
int GetPriority(State s){return states[int(s)].priority;}
bool hovering(State s){return s>=State::HoverIdle&&s<=State::HoverDown;}
bool cruising(State s){return s>=State::FlightStart&&s<=State::FlightDescend;}
bool powered(State s){return s>=State::BoostStart&&s<=State::SuperBoost;}
bool supersonic(State s){return s==State::SuperBoostStart||s==State::SuperBoost;}
bool landingState(State s){return GetPriority(s)==90;}
}
#include "flight_v4.hpp"
namespace BW {
struct AnimationStateMachine {
    using S=State;
    S current,previous,requested;
    Time entered,changed;
    int priority,blend,exitLevel;
    bool skipped;
    int age()const{return int(now-entered);}
    int blendTime(S from,S to)const{
        auto& b=cfg.AnimationBlending;
        if(to==S::TakeOff)return b.GroundTakeOff;
        if(from==S::TakeOff)return b.TakeOffHover;
        if(to==S::Grounded)return b.LandingGround;
        if(to==S::LandingSuperBoost)return b.SuperBoostLanding;
        if(landingState(to))return b.HoverLanding;
        if(to==S::Brake)return b.FlightBrake;
        if(from==S::Brake||from==S::AirStop)return b.BrakeHover;
        if(to==S::BoostStart)return b.FlightBoost;
        if(to==S::SuperBoostStart)return b.BoostSuperBoost;
        if(to==S::BoostExit)return supersonic(from)?b.SuperBoostBoost:b.BoostFlight;
        if(to==S::FlightStart)return b.HoverFlight;
        if(hovering(to)&&!hovering(from))return b.FlightHover;
        if(to==S::HoverForward)return b.HoverForward;
        if(to==S::HoverBackward)return b.HoverBackward;
        if(to==S::HoverLeft||to==S::HoverRight)return b.HoverSide;
        return b.DefaultMs;
    }
    float riseDuration()const{return clamp(cfg.Hover.TakeoffSeconds,.4f,3.f);}
    bool complete()const{
        if(current==S::TakeOff){
            if(age()<1000.f*riseDuration())return false;
            if(animations.main.loop)return true;
        }
        if(skipped)return true;
        if(v4Active()){
            // Use the entry of long manoeuvres without extending control lock.
            if(current==S::BoostStart||current==S::SuperBoostStart)return age()>=blend;
            if(current==S::BoostExit)return age()>=cfg.AnimationBlending.FlightHover;
            if(current==S::Brake)return age()>=967;
            if(current==S::LandingRecovery)return age()>=cfg.AnimationBlending.LandingGround;
            if(current==S::LandingSoft||current==S::LandingHard||current==S::LandingSuperBoost)return age()>=animations.main.length;
        }
        return animations.done();
    }
    bool CanTransition(S to)const{
        if(to==S::Disabled||current==S::Disabled)return true;
        if(current==S::SoftDescent)return to==S::HoverIdle||to==S::SoftTouchdown;
        if(current==S::LandingPrepare)return landingState(to)||to==previous||to==S::Boost||to==S::SuperBoost||to==S::HoverIdle||to==S::Interrupted;
        if(landingState(current))return complete()&&(to==S::LandingRecovery||to==S::Grounded);
        if(to==S::Interrupted||landingState(to))return true;
        if(current==S::TakeOff||current==S::Interrupted||current==S::Recovery)return complete();
        if((previous==S::LandingPrepare&&entered==now)||
           (current==S::FlightNormal&&(to==S::FlightTurnLeft||to==S::FlightTurnRight)))return true;
        if((hovering(to)&&hovering(current))||(cruising(to)&&cruising(current)))
            return age()>=cfg.Animation.DirectionHoldMs;
        return true;
    }
    void OnExit(){
        if(current==S::Disabled)animations.stop();
        if(current==S::Charge||current==S::Jump)skipped=false;
    }
    void OnEnter(S s){
        previous=current;current=s;priority=GetPriority(s);entered=now;
        blend=blendTime(previous,s);skipped=false;
        if(cfg.Debug.LogTransitions)logLine(title(previous),title(current));
        if(s==S::Grounded||s==S::Disabled)animations.stop();
    }
    bool request(S s,Text name=nullptr,bool loop=false,Text dict=nullptr){
        requested=s;
        if(s!=current&&!CanTransition(s))return false;
        if(name){
            if(!dict)dict=cfg.Flight.HoverDict;
            if(is(dict,originalDict)&&(s!=S::TakeOff||loop)&&call(HAS_ANIM_DICT_LOADED,v4Dict)){
                Text replacement=v4Pose(s,name);
                if(replacement&&(animations.main.same(v4Dict,replacement)||real(GET_ANIM_DURATION,v4Dict,replacement)>0)){
                    name=replacement;dict=v4Dict;
                }
            }
            if(current==s&&loop&&!animations.main.same(dict,name)&&int(now-changed)<cfg.Animation.DirectionHoldMs)return false;
            bool different=!animations.main.same(dict,name);
            const bool flightClip=(s>=S::TakeOff&&s<=S::SoftDescent)||s==S::LandingPrepare||s==S::Interrupted||s==S::Recovery;
            // GTAXDEV timeline 0..72 at 24 fps. Only a fresh normal boost
            // starts at frame 20. A turn exit or a recovery keeps its own phase.
            float entry=s==S::BoostStart&&is(dict,v4Dict)&&is(name,"Flying_Accelerate")?20.f/72.f:0;
            if(!animations.request(dict,name,loop,flightClip,current==s?cfg.AnimationBlending.DefaultMs:blendTime(current,s),entry)){
                if(!animations.missing)return false;
                if(loop){
                    Text base=hovering(s)?cfg.Flight.HoverAnim:supersonic(s)?cfg.Flight.SupersonicAnim:cfg.Flight.FlyAnim;
                    if(!animations.request(dict,base,true,flightClip,cfg.AnimationBlending.DefaultMs)){
                        if(animations.missing)animations.failed=true;
                        return false;
                    }
                }else{
                    if(s!=current){OnExit();OnEnter(s);}
                    skipped=true;return true;
                }
            }
            if(different)changed=now;
        }
        if(s!=current){OnExit();OnEnter(s);}
        return true;
    }
    bool one(S s,Text spec){
        auto c=clip(spec);return request(s,c.name,false,c.dict);
    }
    void OnUpdate(bool air){
        animations.update(air,air&&(current==S::HoverIdle||current==S::TakeOff));
        if(animations.failed)request(S::Disabled);
    }
};
}
