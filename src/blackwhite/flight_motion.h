#pragma once
// Included inside bw. A one-shot runs once even if the script ticks faster
// than the engine can report that a new task has started.
namespace motion {
struct Motion {Str name; int ms;};
#include "motions.inc"
enum class Mode { Ground, Hover, Cruise, Boost, Super };
static Mode mode;
static U shiftStart, forwardStart, until, retry;
static bool accelerating, pushing;
static char active[160],dictionary[160];
static Motion next[2],pending;
static void clear(){
    if(*active&&exists(ped))stop(dictionary,active);
    *active=0;until=retry=0;pending=next[0]=next[1]={};
}
static void reset(){
    clear();accelerating=pushing=false;mode=Mode::Ground;
}
static bool show(Motion m,bool loop=false){
    Str d=Flight.HoverDict;Str name=m.name;
    Clip spec{};
    if(eq(name,hover.name))name=Flight.HoverAnim;
    else if(eq(name,flight.name)){d=Flight.FlyDict;name=Flight.FlyAnim;}
    else if(eq(name,superboost.name)){d=Flight.SupersonicDict;name=Flight.SupersonicAnim;}
    else if(eq(name,land.name)||eq(name,takeoff.name)||eq(name,launch.name)){
        spec=parse(eq(name,land.name)?Animations.Landing:eq(name,takeoff.name)?Animations.Takeoff:Animations.SuperJump);
        d=spec.dict;name=spec.name;
    }
    if(!*name||!ready(d))return false;
    if(eq(active,name)&&eq(dictionary,d)&&(!due(retry)||n(IS_ENTITY_PLAYING_ANIM,ped,d,name,3)))return true;
    copy(active,name,sizeof(active));copy(dictionary,d,sizeof(dictionary));
    n(TASK_PLAY_ANIM,ped,d,name,7.f,-6.f,loop?-1:m.ms,loop?9:0,1.f,0,0,0);
    retry=now+180;return true;
}
static void once(Motion m,Motion follow={},Motion last={}){
    next[0]=follow;next[1]=last;until=now+m.ms;
    pending=show(m)?Motion{}:m;
}
static bool playing(){
    if(!until)return false;
    if(!due(until)){
        if(pending.name&&show(pending)){
            until=now+pending.ms;
            pending={};
        }
        return true;
    }
    pending={};
    if(next[0].name){once(next[0],next[1]);return true;}
    until=0;return false;
}
static void landing(bool hard,bool fromSuper){
    reset();
    if(fromSuper)once(superboost_to_land,impact,recover);
    else if(hard)once(impact,recover);
    else once(land);
}
static Mode choose(float y,bool shift){
    if(shift&&!accelerating)shiftStart=now;
    if(y>.2f&&!pushing)forwardStart=now;
    pushing=y>.2f;accelerating=shift;
    if(shift)return now-shiftStart>=U(bound(Flight.SuperboostHoldMs,600,10000))?Mode::Super:Mode::Boost;
    if(pushing&&(mode==Mode::Cruise||mode==Mode::Boost||mode==Mode::Super||now-forwardStart>=280))return Mode::Cruise;
    return Mode::Hover;
}
static Motion direction(Mode m,float x,float y,float vertical){
    bool left=x<-.22f,right=x>.22f,climb=vertical>.32f,dive=vertical<-.32f;
    if(m==Mode::Hover){
        if(climb)return hover_up;
        if(dive)return hover_down;
        if(left)return hover_left;
        if(right)return hover_right;
        return y<-.2f?hover_back:y>.2f?hover_forward:hover;
    }
    if(m==Mode::Super)return left?superboost_left:right?superboost_right:climb?superboost_climb:dive?superboost_dive:superboost;
    if(m==Mode::Boost)return left?boost_left:right?boost_right:climb?boost_climb:dive?boost_dive:boost;
    return left?flight_left:right?flight_right:climb?flight_climb:dive?flight_dive:flight;
}
static void update(Mode desired,float x,float y,float vertical){
    Mode old=mode;mode=desired;
    if(old!=desired){
        if(desired==Mode::Super)once(superboost_in);
        else if(desired==Mode::Boost)once(boost_in);
        else if(desired==Mode::Hover)
            once(old==Mode::Super?superboost_brake:old==Mode::Boost?boost_brake:flight_brake);
        else if(old==Mode::Super)once(superboost_out);
        else if(old==Mode::Boost)once(boost_out);
        else once(hover_to_flight);
    }
    if(!playing())show(direction(mode,x,y,vertical),true);
}
}
