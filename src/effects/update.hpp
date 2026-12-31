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
    // A long frame at flight speed is not necessarily a teleport.
    float elapsed=clamp(float(now-fx.sample)*.001f,dt,.25f);
    bool measured=speed>1;
    if(sonic&&speed<=1&&fx.trailSpeed>1){
        speed=fx.trailSpeed;
        axis=fx.axis;
    }
    bool jump=fx.sampled&&(now-fx.sample>500||(frame.pos-fx.lastPos).length()>5+2*elapsed*(speed+fx.speed));
    if(jump||events.launch||!air){
        fx.axis={};fx.side={};fx.bend=fx.speed=0;
        fx.brake={};fx.wasPowered=false;
        stopTrails();
        if(jump){fx.sonic={};fx.pass.set(100);}
    }
    fx.budget.begin();
    if(fx.preload.every(1000)){
        if(e.PowerParticles||e.Lasers||e.Boost||e.SuperBoost||e.LowPass||e.HardLanding)loadVapor();
        if((e.HardLanding||e.SoftLanding)&&!call(HAS_NAMED_PTFX_ASSET_LOADED,burial))call(REQUEST_NAMED_PTFX_ASSET,burial);
    }
    // Notice a completed streaming request before the next 1 s preload poll.
    if(fx.packGrace.running||(fast&&(sonic?e.SuperBoost:e.Boost)&&!fx.custom&&call(HAS_NAMED_PTFX_ASSET_LOADED,pack)))
        loadVapor();
    touchdown();drawCloud();
    if(e.Takeoff)takeoff();
    if(e.HardLanding){aftermath();fractures();}
    if(!moving&&fx.ripple.live()){
        float t=fx.ripple.phase();
        arc(fx.ripple.origin,up,fx.ripple.size*t,int(65*(1-t)));
    }
    if(e.Sprint)sprint();
    crossing(air&&e.LowPass,jump);
    bool passing=!fx.submerged&&moving&&!jump&&!fx.launch.pulse.live();
    if(!passing||!e.LowPass)fx.wakePower=0;
    if(passing){
        if(e.LowPass&&V{frame.actual.x,frame.actual.y,0}.length()>=12)lowPass(frame.actual,!plainForward);
        else{fx.wakePower=0;if(!plainForward&&e.Hover&&hovering(state))hover();}
    }
    if(!fx.wakePower){fx.spray.stop();fx.sprayRetry={};}
    if(e.Brake)brake(air&&!plainForward&&(moving||stopping),fast,stopping,speed);
    bool trails=sonic?e.SuperBoost:e.Boost;
    if(!air||!trails||fx.submerged)stopTrails();
    else if(!fast||speed<=1)fadeTrails();
    else if(sonic&&measured){fx.trailSpeed=speed;}
    else if(!sonic)fx.trailSpeed=0;
    if(moving&&!plainForward&&speed>1){
        V side=lateral(axis);
        if(e.Turns)turns(axis);
        if(fast&&trails&&!fx.submerged)boost(speed,sonic);
        fx.side=side;
    }else{fx.bend=0;}
    if(!air)fx.chase.close();

    bool allowWave=air&&!fx.submerged&&e.SuperBoost&&cfg.Flight.SonicBoom;
    if(!allowWave){clearWave();fx.wasSuper=false;}
    else superboost(sonic,axis,speed);
    wind(sonic&&e.SuperBoost?2:fast&&e.Boost?1:0);
    fx.wasPowered=fast;fx.axis=axis;fx.speed=speed;
    fx.lastPos=frame.pos;fx.sample=now;fx.sampled=true;
    if(air&&fx.status.busy()){
        int trailsLive=0;
        for(auto& trail:fx.trails)if(trail.id)++trailsLive;
        char summary[112];
        sprintf(summary,"YPT %s  Trails %d/%d  Feet %s/%s  Ring %d",
            fx.custom?"OK":"missing",trailsLive,(e.FootTrailAlpha>0?2:0)+(e.HandTrailAlpha>0?2:0),
            fx.trails[0].id?"bone":"-",fx.trails[1].id?"bone":"-",int(fx.ring.id!=0));
        label(summary,.32f,.16f,.34f);
    }
    if(e.DebugFx){
        char msg[160];
        sprintf(msg,"FX %d/frame %d/s   Fronts %u   Brakes %u   X/Ctrl/Hard %u/%u/%u",
            fx.budget.used,fx.budget.count,fx.fronts,fx.stops,fx.landings[1],fx.landings[2],fx.landings[3]);
        label(msg,.025f,.045f,.32f);
        sprintf(msg,"YPT %s  Feet %d/%d Hands %d/%d A%.2f x%.1f  Slow %d  Sonic %d  Refraction %d Lost %u/%u Failed %u",
            fx.custom?"OK":"missing",fx.trails[0].id,fx.trails[1].id,fx.trails[2].id,fx.trails[3].id,
            fx.fading?0.f:fx.lastAlpha,trailScale(speed),fx.slowWave.id,
            fx.ring.id,fx.echo.id,fx.lostFeet[0],fx.lostFeet[1],fx.failedStarts);
        label(msg,.025f,.07f,.32f);
        if(fx.chase.id){
            const auto& cam=fx.chase;
            sprintf(msg,"Camera %.0f m/s   FOV %.1f   Range %.2f m   Blur %.2f   Shake %.1f mm",
                cam.speed,cam.view,(frame.pos-frame.cam).dot(frame.dir),cam.blur,cam.vibration*1000);
            label(msg,.025f,.095f,.32f);
        }
    }
    events={};
}
}
