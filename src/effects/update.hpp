#pragma once
#include "common.hpp"
#include "takeoff.hpp"
#include "hover.hpp"
#include "flight.hpp"
#include "boost.hpp"
#include "superboost.hpp"
#include "screen_flight.hpp"
#include "turns.hpp"
#include "brake.hpp"
#include "hard_landing.hpp"
#include "soft_landing.hpp"
#include "sprint.hpp"

namespace BW::Fx {
void tick(V correction={}){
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
    if(sonic&&!measured&&fx.sonicSpeed>1){
        speed=fx.sonicSpeed;
        axis=fx.axis;
    }
    // SpeedAssist moves the ped before the particle update. Test only the
    // unexplained displacement for teleports. Keep the whole step for the YPT.
    V step=fx.sampled?frame.pos-fx.lastPos:V{};
    if(!fast||!cfg.Flight.SpeedAssist||correction.length()>HighSpeedMotion::maxAirStep+.01f)
        correction={};
    // A second zero velocity sample must not reduce the allowed travel to
    // five metres while the same boost is still advancing.
    float previous=fx.speed;
    if(fast&&fx.wasPowered&&!measured&&fx.trailSpeed>previous)previous=fx.trailSpeed;
    bool jump=fx.sampled&&(now-fx.sample>500||(step-correction).length()>5+2*elapsed*(speed+previous));
    if(jump||events.launch||!air){
        fx.axis={};fx.side={};fx.bend=fx.speed=0;
        fx.brake={};fx.wasPowered=false;
        stopTrails();
        if(jump){clearWave();fx.pass.set(100);}
    }
    fx.budget.begin();
    fx.ground.prepare();
    if(fx.preload.every(1000)){
        if(e.PowerParticles||e.Lasers||e.Boost||e.SuperBoost||e.LowPass||e.HardLanding||e.SoftLanding||e.Hover||e.Takeoff)loadVapor();
        if(!fx.custom&&(e.HardLanding||e.SoftLanding)&&!call(HAS_NAMED_PTFX_ASSET_LOADED,burial))call(REQUEST_NAMED_PTFX_ASSET,burial);
    }
    // Notice a completed streaming request before the next 1 s preload poll.
    bool burst=events.punch.valid||events.contact.kind!=Landing::None;
    if(fx.packGrace.running||((burst||(fast&&(sonic?e.SuperBoost:e.Boost)))&&
       !fx.custom&&call(HAS_NAMED_PTFX_ASSET_LOADED,pack)))
        loadVapor();
    touchdown();
    if(events.punch.valid)groundImpact(events.punch,1.f,{});
    fx.ground.update();
    fx.cracks.update(fx.ground);
    drawCloud();
    if(e.Takeoff)takeoff();
    aftermath();
    if(!moving&&fx.ripple.live()){
        float t=fx.ripple.phase();
        arc(fx.ripple.origin,up,fx.ripple.size*t,int(65*(1-t)));
    }
    if(e.Sprint)sprint();
    crossing(air&&e.LowPass,jump);
    bool passing=!fx.submerged&&moving&&!jump&&!fx.launch.pulse.live();
    fx.hadWake=fx.wakePower>0&&e.WaterSprayScale>0;
    fx.wakePower=0;
    V flat={frame.actual.x,frame.actual.y,0};
    float horizontal=flat.length();
    bool overWater=false;
    if(auto* boat=Wake::current()){
        // The hull effects tolerate a wave crest up to 0.5 m above the ped.
        // The existing submerged flag still controls trails, not the boat wake.
        const auto& profile=boat->Config();
        bool nearSurface=moving&&!jump&&!fx.launch.pulse.live()&&e.LowPass&&fx.waveValid&&
                         fx.lastGap>=-.5f&&fx.lastGap<=profile.MaxHeightAboveWater;
        overWater=nearSurface&&(fx.lastGap<=0||openWater(frame.pos,fx.waveZ));
        boat->OnTick(frame.hero,overWater,cfg.Sound.Enabled);
        fx.wakePower=boat->Intensity();
    }else overWater=passing&&e.LowPass&&waterPass(flat,horizontal);
    if(!overWater)fx.waterMist={};
    if(passing&&!overWater&&!plainForward){
        if(e.LowPass&&horizontal>=12)dryPass(flat,horizontal);
        else if(e.Hover&&hovering(state))hover();
    }
    if(!fx.wakePower){fx.spray.stop();fx.sprayRetry={};}
    if(e.Brake)brake(air&&!plainForward&&(moving||stopping),fast,stopping,speed);
    bool trails=sonic?e.SuperBoost:e.Boost;
    float trailMps=speed;
    if(fast&&fx.sampled&&!jump&&(correction.length()>.001f||(!measured&&fx.wasPowered))){
        // frame.actual may include the PREVIOUS correction. Sample this
        // frame once, including its correction, even when the frame rate changes.
        float seconds=HighSpeedMotion::interval();
        if(seconds>=.001f&&seconds<=.05f){
            float travelled=step.length()/seconds;
            if(travelled>1)trailMps=travelled;
        }
    }
    if(!air||!trails||fx.submerged)stopTrails();
    else if(!fast||trailMps<=1)fadeTrails();
    else{
        // Keep the sonic threshold on the original measured speed.
        if(sonic&&measured)fx.sonicSpeed=speed;
        else if(!sonic)fx.sonicSpeed=0;
        if(measured)fx.trailSpeed=trailMps;
        // The current body orientation leads the previous physics velocity
        // through a turn. Save it for both feet and for the release fade.
        if(e.LegTrails)fx.trailAxis=flight.rotation.forward();
        else if(axis.length()>.5f)fx.trailAxis=axis;
        // The distance curve fills the path without restarting either layer.
        boost(trailMps,sonic,correction);
    }
    condensation(fast&&trails&&!fx.submerged&&!jump,sonic,axis,trailMps);
    if(moving&&!plainForward&&speed>1){
        V side=lateral(axis);
        if(e.Turns)turns(axis);
        fx.side=side;
    }else{fx.bend=0;}
    if(!air)fx.chase.close();

    bool allowWave=air&&!fx.submerged&&e.SuperBoost&&cfg.Flight.SonicBoom;
    if(!allowWave){clearWave();fx.wasSuper=false;}
    else superboost(sonic,axis,speed);
    screenFlight(air,correction);
    wind(sonic&&e.SuperBoost?2:fast&&e.Boost?1:0);
    fx.wasPowered=fast;fx.axis=axis;fx.speed=speed;
    fx.lastPos=frame.pos;fx.sample=now;fx.sampled=true;
    if(air&&fx.status.busy()){
        int trailsLive=0,wanted=0,feet[2]={};
        for(int i=0;i<trailCount;i++){
            if(limbAlpha(i)>0)++wanted;
            if(!fx.trails[i].id)continue;
            ++trailsLive;
            if(trailSources[i].foot>=0)++feet[trailSources[i].foot];
        }
        char summary[112];
        Text renderer=fx.usingScreen||(e.ScreenFlightFx&&!Screen::available())?Screen::status():"native";
        if(e.LegTrails&&fx.projectedFeet){
            sprintf(summary,"YPT %s  Trails DX11 %d/2  Ring %s  Hands %d/2  Lens %d/2  %s",
                fx.custom?"loaded":"missing",fx.projectedFeet,fx.projectedRing?"DX11":fx.ring.id?"1":"0",fx.projectedHands,
                fx.projectedLenses+int(fx.echo.id!=0)+int(fx.slowWave.id!=0),renderer);
        }else sprintf(summary,"YPT %s  Trails %d/%d  Feet %d/%d  Ring %d  Lens %d/2  %s",
            fx.custom?"loaded":"missing",trailsLive,wanted,feet[0],feet[1],int(fx.ring.id!=0),
            fx.projectedLenses+int(fx.echo.id!=0)+int(fx.slowWave.id!=0),renderer);
        label(summary,.24f,.16f,.34f);
    }
    if(e.DebugFx){
        char msg[160];
        sprintf(msg,"FX %d/frame %d/s   Fronts %u   Brakes %u   X/Ctrl/Hard %u/%u/%u",
            fx.budget.used,fx.budget.count,fx.fronts,fx.stops,fx.landings[1],fx.landings[2],fx.landings[3]);
        label(msg,.025f,.045f,.32f);
        sprintf(msg,"YPT %s  Outer %d/%d  Inner %d/%d  Hands %d/%d",
            fx.custom?"loaded":"missing",fx.trails[0].id,fx.trails[1].id,fx.trails[2].id,fx.trails[3].id,
            fx.trails[4].id,fx.trails[5].id);
        label(msg,.025f,.07f,.32f);
        sprintf(msg,"Slow %d  Sonic %d  Refraction %d  Lost %u/%u  Failed %u",
            fx.slowWave.id,fx.ring.id,fx.echo.id,fx.lostFeet[0],fx.lostFeet[1],fx.failedStarts);
        label(msg,.025f,.145f,.32f);
        if(fx.waterKnown&&fx.lastGap>=-.5f&&fx.lastGap<10){
            if(auto* boat=Wake::current())
                sprintf(msg,"BW71  Water %.2f m  Wake %.0f%%  Core %d/2  Sound ID %s",
                        fx.lastGap,100.f*fx.wakePower,boat->EmitterCount(),boat->HasSoundSlot()?"yes":"no");
            else sprintf(msg,"BW71  Water %.2f m  Height factor %.0f%%  Wake %.0f%%",
                         fx.lastGap,100.f*waterProximity(fx.lastGap),100.f*fx.wakePower);
            label(msg,.025f,.195f,.32f);
        }
        if(fx.projectedCuts||fx.projectedLenses){
            sprintf(msg,"BW71  DX11 cracks %d  lenses %d/2  %s",fx.projectedCuts,fx.projectedLenses,Screen::status());
            label(msg,.025f,.17f,.32f);
        }
        if(fast){
            sprintf(msg,"Trail step %.2f m   Assist %.2f m   %.0f m/s   A%.2f x%.1f",
                step.length(),correction.length(),trailMps,fx.fading?0.f:fx.lastAlpha,trailScale(trailMps));
            label(msg,.025f,.12f,.32f);
        }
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
