#pragma once
#include "common.hpp"
#include "takeoff.hpp"
#include "hover.hpp"
#include "flight.hpp"
#include "boost.hpp"
#include "superboost.hpp"
#include "turns.hpp"
#include "hard_landing.hpp"
#include "soft_landing.hpp"
#include "sprint.hpp"

namespace BW::Fx {
void tick(){
    auto& e=cfg.Effects;
    if(fx.preload.every(2000)&&!call(HAS_NAMED_PTFX_ASSET_LOADED,"core"))
        call(REQUEST_NAMED_PTFX_ASSET,"core");
    if(e.Takeoff)takeoff();
    if(e.Hover)hover();
    if(e.HardLanding)hardLanding();
    if(e.SoftLanding)softLanding();
    if(e.Sprint)sprint();
    State state=flight.current;
    float speed=flight.velocity.length();
    bool flying=flight.air&&speed>1&&(hovering(state)||cruising(state)||powered(state));
    V axis=flight.velocity.normal();
    bool fast=flying&&powered(state);
    bool sonic=fast&&supersonic(state)&&e.SuperBoost;
    if(flying&&e.Flight&&(cruising(state)||state==State::HoverForward))flow(axis,speed);
    if(flying&&e.Turns)turns(axis,speed);
    if(fast&&e.Boost)boost(axis,speed);
    wind(sonic?2:fast&&e.Boost?1:0);
    if(e.SuperBoost)superboost(sonic,axis);
    events={};
}
}
