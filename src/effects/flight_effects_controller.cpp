#include "effects/flight_effects_controller.h"

#include <algorithm>
#include <cmath>

#include "main.h"
#include "natives.h"

namespace superman {
namespace {
constexpr float kBoostFov=72.0f;
constexpr float kNormalFov=60.0f;
char kCoreAsset[]="core";
char kSonicShake[]="SMALL_EXPLOSION_SHAKE";
char kDiveShake[]="SKY_DIVING_SHAKE";
char kLandingSound[]="5_SEC_WARNING";
char kSoundSet[]="HUD_MINI_GAME_SOUNDSET";
char kTakeoffDust[]="ent_dst_dust";
char kLandingDust[]="ent_dst_concrete_large";
char kSonicFlash[]="exp_grd_flare";
void requestCorePtfx(bool& requested) {
    if (!requested) {
        GRAPHICS::REQUEST_NAMED_PTFX_ASSET(kCoreAsset);
        requested=true;
    }
}
void spawnImpactDust(Ped ped) {
    const Vector3 p=ENTITY::GET_ENTITY_COORDS(ped,TRUE);
    requestCorePtfx(*([]() -> bool* { static bool loaded=false; return &loaded; })());
    if (GRAPHICS::HAS_NAMED_PTFX_ASSET_LOADED(kCoreAsset)) {
        GRAPHICS::USE_PARTICLE_FX_ASSET(kCoreAsset);
        GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(
            kLandingDust,p.x,p.y,p.z-0.85f,0.0f,0.0f,0.0f,
            1.8f,FALSE,FALSE,FALSE);
    }
}
}

void FlightEffectsController::update(Ped player, FlightState state, float speed) {
    if (!enabled_ || !player || !ENTITY::DOES_ENTITY_EXIST(player)) {
        CAM::STOP_GAMEPLAY_CAM_SHAKING(TRUE);
        previousState_=state;
        return;
    }
    const bool fast=state==FlightState::Boost || state==FlightState::Superboost;
    if (fast) {
        const float ratio=std::clamp(speed/333.3333f,0.0f,1.0f);
        if (CAM::GET_RENDERING_CAM()!=0) CAM::SET_CAM_FOV(CAM::GET_RENDERING_CAM(),kNormalFov+(kBoostFov-kNormalFov)*ratio);
        if (!CAM::IS_GAMEPLAY_CAM_SHAKING()) {
            CAM::SHAKE_GAMEPLAY_CAM(kDiveShake,0.15f+ratio*0.45f);
        }
        CAM::SET_GAMEPLAY_CAM_SHAKE_AMPLITUDE(0.15f+ratio*0.45f);
    } else {
        CAM::STOP_GAMEPLAY_CAM_SHAKING(TRUE);
        if (CAM::GET_RENDERING_CAM()!=0) CAM::SET_CAM_FOV(CAM::GET_RENDERING_CAM(),kNormalFov);
    }
    if (state==FlightState::Takeoff && previousState_!=FlightState::Takeoff) onTakeoff(player);
    previousState_=state;
}

void FlightEffectsController::onTakeoff(Ped player) {
    if (!enabled_ || !player || !ENTITY::DOES_ENTITY_EXIST(player)) return;
    const Vector3 p=ENTITY::GET_ENTITY_COORDS(player,TRUE);
    requestCorePtfx(ptfxRequested_);
    if (GRAPHICS::HAS_NAMED_PTFX_ASSET_LOADED("core")) {
        GRAPHICS::USE_PARTICLE_FX_ASSET("core");
        GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(
            kTakeoffDust,p.x,p.y,p.z-0.8f,0.0f,0.0f,0.0f,0.9f,FALSE,FALSE,FALSE);
    }
}
void FlightEffectsController::onSonicBoom(Ped player) {
    if (!enabled_) return;
    AUDIO::PLAY_SOUND_FRONTEND(-1,kLandingSound,kSoundSet,TRUE);
    const Vector3 p=ENTITY::GET_ENTITY_COORDS(player,TRUE);
    requestCorePtfx(ptfxRequested_);
    if (GRAPHICS::HAS_NAMED_PTFX_ASSET_LOADED("core")) {
        GRAPHICS::USE_PARTICLE_FX_ASSET("core");
        GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(
            kSonicFlash,p.x,p.y,p.z,0.0f,0.0f,0.0f,1.2f,FALSE,FALSE,FALSE);
    }
    CAM::SHAKE_GAMEPLAY_CAM(kSonicShake,0.35f);
}

void FlightEffectsController::onLanding(Ped player) {
    if (!enabled_ || !player || !ENTITY::DOES_ENTITY_EXIST(player)) return;
    spawnImpactDust(player);
    CAM::SHAKE_GAMEPLAY_CAM(kSonicShake,0.8f);
    AUDIO::PLAY_SOUND_FRONTEND(-1,"5_SEC_WARNING","HUD_MINI_GAME_SOUNDSET",TRUE);

    const Vector3 center=ENTITY::GET_ENTITY_COORDS(player,TRUE);
    Vehicle vehicles[128]{};
    const int count=worldGetAllVehicles(vehicles,128);
    for (int i=0;i<count && i<128;++i) {
        const Vehicle v=vehicles[i];
        if (!v || !ENTITY::DOES_ENTITY_EXIST(v)) continue;
        const Vector3 p=ENTITY::GET_ENTITY_COORDS(v,TRUE);
        const float dx=p.x-center.x,dy=p.y-center.y,dz=p.z-center.z;
        const float d2=dx*dx+dy*dy+dz*dz;
        if (d2>64.0f || d2<0.01f) continue;
        const float d=std::sqrt(d2);
        const float power=(1.0f-d/8.0f)*18.0f;
        ENTITY::APPLY_FORCE_TO_ENTITY(v,1,dx/d*power,dy/d*power,
            std::max(2.0f,power*0.35f),0.0f,0.0f,0.0f,0,FALSE,TRUE,TRUE,FALSE,TRUE);
    }
}

void FlightEffectsController::shutdown() noexcept {
    CAM::STOP_GAMEPLAY_CAM_SHAKING(TRUE);
    CAM::SET_GAMEPLAY_CAM_FOV(kNormalFov);
    previousState_=FlightState::Grounded;
}
}
