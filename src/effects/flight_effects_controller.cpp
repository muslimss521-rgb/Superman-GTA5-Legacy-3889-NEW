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
char kAirTrailFx[]="veh_rocket_boost";
void requestCorePtfx(bool& requested) {
    if (!requested) {
        invoke<Void>(0xB80D8756B4668AB6, kCoreAsset);
        requested=true;
    }
}
void spawnImpactDust(Ped ped) {
    const Vector3 p=ENTITY::GET_ENTITY_COORDS(ped,TRUE);
    requestCorePtfx(*([]() -> bool* { static bool loaded=false; return &loaded; })());
    if (invoke<BOOL>(0x8702416E512EC454, kCoreAsset)) {
        invoke<Void>(0x6C38AF3693A69A91, kCoreAsset);
        GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(
            kLandingDust,p.x,p.y,p.z-0.85f,0.0f,0.0f,0.0f,
            1.8f,FALSE,FALSE,FALSE);
    }
}
}

void FlightEffectsController::update(Ped player, FlightState state, float speed) {
    if (!enabled_ || !player || !ENTITY::DOES_ENTITY_EXIST(player)) {
        if (cameraShakeEnabled_) CAM::STOP_GAMEPLAY_CAM_SHAKING(TRUE);
        previousState_=state;
        return;
    }
    const bool fast=state==FlightState::Boost || state==FlightState::Superboost;
    if (fast) {
        const float ratio=std::clamp(speed/333.3333f,0.0f,1.0f);
        requestCorePtfx(ptfxRequested_);
        if (airTrailFx_==-1 && invoke<BOOL>(0x8702416E512EC454,kCoreAsset)) {
            invoke<Void>(0x6C38AF3693A69A91,kCoreAsset);
            airTrailFx_=GRAPHICS::START_PARTICLE_FX_LOOPED_ON_ENTITY(
                kAirTrailFx,player,0.0f,0.0f,-0.55f,0.0f,0.0f,0.0f,
                0.75f,FALSE,FALSE,FALSE);
        }
        if (CAM::GET_RENDERING_CAM()!=0) CAM::SET_CAM_FOV(CAM::GET_RENDERING_CAM(),kNormalFov+(kBoostFov-kNormalFov)*ratio);
        if (cameraShakeEnabled_ && !CAM::IS_GAMEPLAY_CAM_SHAKING()) {
            CAM::SHAKE_GAMEPLAY_CAM(kDiveShake,0.15f+ratio*0.45f);
        }
        if (cameraShakeEnabled_) CAM::SET_GAMEPLAY_CAM_SHAKE_AMPLITUDE(0.05f+ratio*0.30f);
    } else {
        if (airTrailFx_!=-1) {
            GRAPHICS::STOP_PARTICLE_FX_LOOPED(airTrailFx_,TRUE);
            airTrailFx_=-1;
        }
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
    if (invoke<BOOL>(0x8702416E512EC454,kCoreAsset)) {
        invoke<Void>(0x6C38AF3693A69A91,kCoreAsset);
        GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(
            kTakeoffDust,p.x,p.y,p.z-0.8f,0.0f,0.0f,0.0f,0.9f,FALSE,FALSE,FALSE);
    }
}
void FlightEffectsController::onSonicBoom(Ped player) {
    if (!enabled_ || !sonicBoomEnabled_) return;
    AUDIO::PLAY_SOUND_FRONTEND(-1,kLandingSound,kSoundSet,TRUE);
    const Vector3 p=ENTITY::GET_ENTITY_COORDS(player,TRUE);
    requestCorePtfx(ptfxRequested_);
    if (invoke<BOOL>(0x8702416E512EC454,kCoreAsset)) {
        invoke<Void>(0x6C38AF3693A69A91,kCoreAsset);
        GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(
            kSonicFlash,p.x,p.y,p.z,0.0f,0.0f,0.0f,1.2f,FALSE,FALSE,FALSE);
    }
    if (cameraShakeEnabled_) CAM::SHAKE_GAMEPLAY_CAM(kSonicShake,0.35f);
}

void FlightEffectsController::onLanding(Ped player) {
    if (!enabled_ || !landingShockwaveEnabled_ || !player || !ENTITY::DOES_ENTITY_EXIST(player)) return;
    spawnImpactDust(player);
    if (cameraShakeEnabled_) CAM::SHAKE_GAMEPLAY_CAM(kSonicShake,0.65f);
    AUDIO::PLAY_SOUND_FRONTEND(-1,kLandingSound,kSoundSet,TRUE);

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

    int peds[128]{};\n    const int pedCount=worldGetAllPeds(peds,128);\n    for (int i=0;i<pedCount && i<128;++i) {\n        const Ped target=peds[i];\n        if (!target || target==player || !ENTITY::DOES_ENTITY_EXIST(target)) continue;\n        const Vector3 p=ENTITY::GET_ENTITY_COORDS(target,TRUE);\n        const float dx=p.x-center.x,dy=p.y-center.y,dz=p.z-center.z;\n        const float d2=dx*dx+dy*dy+dz*dz;\n        if (d2>56.25f || d2<0.01f) continue;\n        const float d=std::sqrt(d2);\n        const float power=(1.0f-d/7.5f)*10.0f;\n        ENTITY::APPLY_FORCE_TO_ENTITY(target,1,dx/d*power,dy/d*power,\n            std::max(1.5f,power*0.45f),0.0f,0.0f,0.0f,0,FALSE,TRUE,TRUE,FALSE,TRUE);\n    }\n\n    Object objects[128]{};
    const int objectCount=worldGetAllObjects(reinterpret_cast<int*>(objects),128);
    for (int i=0;i<objectCount && i<128;++i) {
        const Object object=objects[i];
        if (!object || !ENTITY::DOES_ENTITY_EXIST(object)) continue;
        const Vector3 p=ENTITY::GET_ENTITY_COORDS(object,TRUE);
        const float dx=p.x-center.x,dy=p.y-center.y,dz=p.z-center.z;
        const float d2=dx*dx+dy*dy+dz*dz;
        if (d2>49.0f || d2<0.01f) continue;
        const float d=std::sqrt(d2);
        const float power=(1.0f-d/7.0f)*12.0f;
        ENTITY::APPLY_FORCE_TO_ENTITY(object,1,dx/d*power,dy/d*power,
            std::max(1.0f,power*0.25f),0.0f,0.0f,0.0f,0,FALSE,TRUE,TRUE,FALSE,TRUE);
    }
}

void FlightEffectsController::shutdown() noexcept {
    if (airTrailFx_!=-1) {
        GRAPHICS::STOP_PARTICLE_FX_LOOPED(airTrailFx_,TRUE);
        airTrailFx_=-1;
    }
    CAM::STOP_GAMEPLAY_CAM_SHAKING(TRUE);
    if (CAM::GET_RENDERING_CAM()!=0) CAM::SET_CAM_FOV(CAM::GET_RENDERING_CAM(),kNormalFov);
    previousState_=FlightState::Grounded;
}
}
