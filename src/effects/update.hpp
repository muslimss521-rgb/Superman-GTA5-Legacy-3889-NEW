#pragma once
#include "common.hpp"
#include "takeoff.hpp"
#include "hover.hpp"
#include "flight.hpp"
#include "boost.hpp"
#include "superboost.hpp"
#include "turns.hpp"
#include "brake.hpp"
#include "hard_landing.hpp"
#include "soft_landing.hpp"
#include "sprint.hpp"

namespace BW::Fx {
void tick(){
    auto& e=cfg.Effects;
    State state=flight.current;
    float speed=frame.actual.length();
    V axis=speed>1?frame.actual.normal():V{};
    bool air=flight.air&&!flight.landed;
    bool moving=air&&(hovering(state)||cruising(state)||powered(state));
    bool fast=moving&&powered(state),sonic=fast&&supersonic(state);
    bool plainForward=moving&&!fast&&(input.y>.15f||cruising(state)||state==State::HoverForward);
    bool stopping=state==State::BoostExit||state==State::Brake||state==State::AirStop;
    bool jump=fx.sampled&&(now-fx.sample>180||(frame.pos-fx.lastPos).length()>5+2*dt*(speed+fx.speed));
    if(jump||events.launch||!air){
        fx.samples=0;fx.trailGain=0;
        fx.axis={};fx.side={};fx.bend=fx.speed=fx.compression=0;
        fx.brake={};fx.wasPowered=false;
        stopFeet();
        if(jump){fx.sonic={};fx.pass.set(100);}
    }
    fx.budget.begin();
    if(fx.preload.every(1000)){
        if(e.PowerParticles||e.Lasers||e.Boost||e.SuperBoost||e.LowPass||e.HardLanding)loadVapor();
        if((e.HardLanding||e.SoftLanding)&&!call(HAS_NAMED_PTFX_ASSET_LOADED,burial))call(REQUEST_NAMED_PTFX_ASSET,burial);
    }
    touchdown();drawCloud();
    if(e.Takeoff)takeoff();
    if(e.HardLanding){aftermath();fractures();}
    if(fx.ripple.live()){
        float t=fx.ripple.phase();
        arc(fx.ripple.origin,up,fx.ripple.size*t,int(65*(1-t)));
    }
    if(e.Sprint)sprint();
    crossing(air&&e.LowPass,jump);
    bool passing=!fx.submerged&&moving&&!jump&&!fx.launch.pulse.live();
    if(!passing||!e.LowPass)fx.foamCount=0;
    if(passing){
        if(e.LowPass&&V{frame.actual.x,frame.actual.y,0}.length()>=12)lowPass(frame.actual,!plainForward);
        else{fx.foamCount=0;if(!plainForward&&e.Hover&&hovering(state))hover();}
    }
    if(!fx.foamCount){fx.spray.stop();fx.sprayRetry={};}
    fx.compression+=((fast?1.f:0.f)-fx.compression)*filterGain(17);
    if(e.Brake)brake(air&&!plainForward&&(moving||stopping),fast,stopping,speed);
    bool trails=sonic?e.SuperBoost:e.Boost;
    if(!air||!trails||fx.submerged)stopFeet();
    else if(!fast||speed<=1)fadeFeet();
    if(moving&&!plainForward&&speed>1){
        V side=lateral(axis);
        if(e.Flight&&!fast)flow(axis,side,speed);
        if(e.Turns)turns(axis);
        if(fast&&trails&&!fx.submerged)boost(speed,sonic);
        fx.side=side;
    }else{fx.bend=0;}
    bool drawFast=fast&&trails&&speed>1&&(sonic?e.SuperBoostTrailMax>0:e.BoostTrailMax>0&&e.BoostTrailAlpha>0);
    if(air&&!jump)footWake(axis,speed,drawFast,sonic,plainForward&&e.Flight);
    if(!air)fx.chase.close();

    superboost(!fx.submerged&&e.SuperBoost&&sonic&&cfg.Flight.SonicBoom,axis,speed);
    wind(sonic&&e.SuperBoost?2:fast&&e.Boost?1:0);
    fx.wasPowered=fast;fx.axis=axis;fx.speed=speed;
    fx.lastPos=frame.pos;fx.sample=now;fx.sampled=true;
    if(e.DebugFx){
        char msg[160];
        sprintf(msg,"FX %d/frame %d/s   Fronts %u   Brakes %u   X/Ctrl/Hard %u/%u/%u",
            fx.budget.used,fx.budget.count,fx.fronts,fx.stops,fx.landings[1],fx.landings[2],fx.landings[3]);
        label(msg,.025f,.045f,.32f);
        sprintf(msg,"YPT %s  L/R %d/%d  Slow %d  Sonic %d  Refraction %d",
            fx.custom?"OK":fx.loaded?"legacy":"missing",fx.feet[0].id,fx.feet[1].id,
            fx.slowWave.id,
            fx.ring.id,fx.echo.id);
        label(msg,.025f,.07f,.32f);
    }
    events={};
}
}
