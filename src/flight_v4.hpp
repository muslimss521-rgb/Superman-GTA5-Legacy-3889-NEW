#pragma once
namespace BW {
constexpr Text v4Dict="gtaxdev@flight_v4";
constexpr Text originalDict="gtaxdev@flight";

bool impactPose(State s){
    return s==State::LandingSoft||s==State::LandingHard||s==State::LandingSuperBoost;
}
Text v4LandingPose(Text dict,bool manual){
    if(!is(dict,originalDict)||!call(HAS_ANIM_DICT_LOADED,v4Dict))return nullptr;
    constexpr Text fist="Landing_Fist",knee="Kneeling_Tired";
    if(manual&&real(GET_ANIM_DURATION,v4Dict,fist)>0)return fist;
    // Falls after a jump and V4 dictionaries from before BW70.
    return real(GET_ANIM_DURATION,v4Dict,knee)>0?knee:nullptr;
}

// Leave the tap/hold decision animation-free in V4. The takeoff and
// stationary hover share the same looping task.
bool hasIdle(){
    return is(cfg.Flight.HoverDict,originalDict)&&is(clip(cfg.Animations.Takeoff).dict,originalDict)&&
        call(HAS_ANIM_DICT_LOADED,v4Dict)&&real(GET_ANIM_DURATION,v4Dict,"Levitate_Idle")>0;
}
// Keep explicit custom dictionaries and the original jump untouched.
Text v4Pose(State s,Text original){
    using S=State;
    switch(s){
    case S::TakeOff:
    case S::SoftDescent:case S::HoverIdle:case S::HoverUp:case S::HoverDown:return "Levitate_Idle";
    case S::HoverForward:return "Levitate_Forward";
    case S::HoverBackward:return "Levitate_Backward";
    case S::HoverLeft:return "Levitate_Turn_Left";
    case S::HoverRight:return "Levitate_Turn_Right";
    case S::FlightTurnLeft:return "Levitate_Turn_Left";
    case S::FlightTurnRight:return "Levitate_Turn_Right";
    case S::FlightNormal:return "Levitate_Forward";
    case S::FlightAscend:case S::FlightDescend:return "Flying_Forward";
    case S::BoostStart:return "Flying_Accelerate";
    case S::SuperBoostStart:return "Flying_Accelerate_Super";
    case S::Boost:case S::SuperBoost:{
        bool super=s==S::SuperBoost;
        if(strstr(original,"left"))return super?"Flying_Turn_Left_Super":"Flying_Turn_Left";
        if(strstr(original,"right"))return super?"Flying_Turn_Right_Super":"Flying_Turn_Right";
        if(strstr(original,"climb")||strstr(original,"dive"))
            return super?"Flying_Forward_Super":"Flying_Forward";
        return super?"Flying_Accelerate_Super":"Flying_Accelerate";
    }
    case S::BoostExit:return "Flying_Backward";
    case S::Brake:return is(original,"superboost_brake")?"Flying_Backward_Super":"Flying_Backward";
    case S::LandingPrepare:
        if(is(original,"superboost_dive"))return "Flying_Forward_Super";
        if(is(original,"boost_dive"))return "Flying_Forward";
        return is(original,"hover_down")?"Levitate_Idle":"Levitate_Forward";
    default:return nullptr;
    }
}
Text reversalClip(State s,bool positive){
    if(hovering(s))return positive?"Levitate_Turn_Forward":"Levitate_Turn_Back";
    if(supersonic(s))return positive?"Flying_Turn_Forward_Super":"Flying_Turn_Back_Super";
    return positive?"Flying_Turn_Forward":"Flying_Turn_Back";
}
bool v4Active(){return is(animations.main.dict,v4Dict);}
bool reversing(){
    Text name=animations.main.name;
    return v4Active()&&(strstr(name,"_Turn_Back")||strstr(name,"_Turn_Forward"));
}
}
