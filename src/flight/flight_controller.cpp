#include "flight/flight_controller.h"

#include <Windows.h>
#include <algorithm>
#include <cmath>

#include "natives.h"

namespace superman {
namespace {
constexpr float kRad = 0.01745329251994329577f;
constexpr float kDeg = 57.29577951308232f;
constexpr float kEpsilon = 0.001f;
constexpr std::uint64_t kSweepStartHash = 0x28579D1B8F8AAC80ULL;
constexpr std::uint64_t kSweepResultHash = 0x3D87450E15D98694ULL;
constexpr float kSweepHeights[3] = {0.20f, 0.90f, 1.60f};

float clampf(float v, float lo, float hi) { return std::max(lo, std::min(v, hi)); }
float length(float x, float y, float z) { return std::sqrt(x*x+y*y+z*z); }
// Экспоненциальное сглаживание не зависит от FPS: 1-exp(-rate*dt).
float smoothRate(float rate, float dt) { return 1.0f - std::exp(-rate * clampf(dt, 0.0f, 0.05f)); }
bool down(int key) { return (GetAsyncKeyState(key) & 0x8000) != 0; }

void suppressControls() {
    CONTROLS::DISABLE_CONTROL_ACTION(0,144,true);
    CONTROLS::DISABLE_CONTROL_ACTION(0,145,true);
    CONTROLS::DISABLE_CONTROL_ACTION(0,21,true);
    CONTROLS::DISABLE_CONTROL_ACTION(0,22,true);
    CONTROLS::DISABLE_CONTROL_ACTION(0,36,true);
    CONTROLS::DISABLE_CONTROL_ACTION(0,44,true);
    CONTROLS::DISABLE_CONTROL_ACTION(0,140,true);
    CONTROLS::DISABLE_CONTROL_ACTION(0,141,true);
    CONTROLS::DISABLE_CONTROL_ACTION(0,142,true);
}
} // namespace

void FlightController::initialize(const FlightConfig& config) {
    config_ = config;
    configured_ = true;
}

void FlightController::clearSweeps() noexcept {
    for (auto& s : sweeps_) s = Sweep{};
}

void FlightController::enable(Ped ped) {
    if (!config_.enabled || ped == 0 || !ENTITY::DOES_ENTITY_EXIST(ped)) return;
    active_ = true;
    const bool alreadyAirborne = ENTITY::IS_ENTITY_IN_AIR(ped) ||
                                ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped) > 1.25f;
    state_ = alreadyAirborne ? FlightState::Hover : FlightState::Takeoff;
    stateTimer_ = 0.0f;
    speed_ = 0.0f;
    velocity_ = {};
    superboostLatched_ = false;
    superboostReleaseBraking_ = false;
    previousShift_ = down(config_.boostKey);
    takeoffStarted_ = !alreadyAirborne;
    if (takeoffStarted_) { velocity_.z = config_.takeoffImpulse; speed_ = config_.takeoffImpulse; }
    clearSweeps();

    WEAPON::REMOVE_WEAPON_FROM_PED(ped, 0xFBAB5776);
    PED::SET_PED_COMPONENT_VARIATION(ped, 5, 0, 0, 0);
    PED::SET_PED_CAN_RAGDOLL(ped, false);
    PED::SET_PED_CONFIG_FLAG(ped, 362, false);
    PED::SET_PED_CONFIG_FLAG(ped, 363, false);
    PED::SET_PED_RESET_FLAG(ped, 217, true);
    ENTITY::SET_ENTITY_HAS_GRAVITY(ped, false);
    ENTITY::SET_ENTITY_VELOCITY(ped, 0.0f, 0.0f, 0.0f);
    if (takeoffStarted_) ENTITY::SET_ENTITY_VELOCITY(ped, 0.0f, 0.0f, config_.takeoffImpulse);
}

void FlightController::disable(Ped ped) noexcept {
    if (ped && ENTITY::DOES_ENTITY_EXIST(ped)) {
        const Vector3 rot = ENTITY::GET_ENTITY_ROTATION(ped, 2);
        ENTITY::SET_ENTITY_ROTATION(ped, 0.0f, 0.0f, rot.z, 2, TRUE);
        ENTITY::SET_ENTITY_HAS_GRAVITY(ped, true);
        ENTITY::SET_ENTITY_VELOCITY(ped, velocity_.x, velocity_.y, velocity_.z);
        PED::SET_PED_CAN_RAGDOLL(ped, true);
        PED::SET_PED_CONFIG_FLAG(ped, 362, false);
        PED::SET_PED_CONFIG_FLAG(ped, 363, false);
    }
    active_=false; state_=FlightState::Grounded; speed_=0.0f;\n    bodyPitch_=0.0f; bodyRoll_=0.0f; fallTaskCleared_=false;
    velocity_={}; superboostLatched_=false; superboostReleaseBraking_=false; stateTimer_=0.0f;
    clearSweeps();
}

bool FlightController::consumeSonicBoom() noexcept {
    const bool value=sonicBoomPending_; sonicBoomPending_=false; return value;
}
bool FlightController::consumeLandingImpact() noexcept {
    const bool value=landingPending_; landingPending_=false; return value;
}

bool FlightController::updateSuperboostSweep(Ped ped, const Vec3& displacement, float dt) {
    bool pending=false;
    for (const auto& s : sweeps_) if (s.handle != 0 && !s.complete) pending=true;

    if (!pending) {
        const Vector3 p=ENTITY::GET_ENTITY_COORDS(ped,TRUE);
        pendingStart_={p.x,p.y,p.z};
        pendingTarget_={p.x+displacement.x*dt,p.y+displacement.y*dt,p.z+displacement.z*dt};
        for (int i=0;i<3;++i) {
            const int h=invoke<int>(kSweepStartHash,
                p.x,p.y,p.z+kSweepHeights[i],
                pendingTarget_.x,pendingTarget_.y,pendingTarget_.z+kSweepHeights[i],
                config_.superboostCollisionRadius,511,ped,7);
            sweeps_[i].handle=h;
            sweeps_[i].complete=(h==0);
            sweeps_[i].hit=false;
        }
        return false;
    }

    bool allDone=true, anyHit=false;
    float safeDistance=1.0e9f;
    for (int i=0;i<3;++i) {
        auto& s=sweeps_[i];
        if (s.handle==0) continue;
        if (!s.complete) {
            BOOL hit=FALSE; Vector3 pos{}, normal{}; Entity hitEntity=0;
            const int result=invoke<int>(kSweepResultHash,s.handle,&hit,&pos,&normal,&hitEntity);
            if (result==1) { allDone=false; continue; }
            s.complete=true; s.hit=(result==2 && hit!=FALSE);
            s.position=pos; s.normal=normal;
        }
        if (s.hit) {
            anyHit=true;
            const float dx=s.position.x-pendingStart_.x;
            const float dy=s.position.y-pendingStart_.y;
            const float dz=(s.position.z-kSweepHeights[i])-pendingStart_.z;
            const float seg=length(pendingTarget_.x-pendingStart_.x,
                                   pendingTarget_.y-pendingStart_.y,
                                   pendingTarget_.z-pendingStart_.z);
            if (seg>kEpsilon) safeDistance=std::min(safeDistance,
                std::max(0.0f,(dx*(pendingTarget_.x-pendingStart_.x)+
                dy*(pendingTarget_.y-pendingStart_.y)+
                dz*(pendingTarget_.z-pendingStart_.z))/seg-config_.collisionClearance));
        }
    }
    if (!allDone) return false;

    if (anyHit) {
        const float seg=length(pendingTarget_.x-pendingStart_.x,
                               pendingTarget_.y-pendingStart_.y,
                               pendingTarget_.z-pendingStart_.z);
        const float t=seg>kEpsilon ? clampf(safeDistance/seg,0.0f,1.0f) : 0.0f;
        ENTITY::SET_ENTITY_COORDS_NO_OFFSET(ped,
            pendingStart_.x+(pendingTarget_.x-pendingStart_.x)*t,
            pendingStart_.y+(pendingTarget_.y-pendingStart_.y)*t,
            pendingStart_.z+(pendingTarget_.z-pendingStart_.z)*t,FALSE,FALSE,FALSE);
        superboostLatched_=false;
        const bool groundHit=ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped)<=1.25f &&
                             velocity_.z<0.0f;
        velocity_={}; speed_=0.0f;
        state_=groundHit ? FlightState::Landing : FlightState::Hover;
        if (groundHit) { active_=false; landingPending_=true; ENTITY::SET_ENTITY_HAS_GRAVITY(ped,true); }
    } else {
        ENTITY::SET_ENTITY_COORDS_NO_OFFSET(ped,pendingTarget_.x,pendingTarget_.y,
                                             pendingTarget_.z,FALSE,FALSE,FALSE);
    }
    clearSweeps();
    return true;
}

void FlightController::update(float deltaSeconds) {
    if (!configured_) return;
    const float dt=clampf(deltaSeconds,0.0f,0.05f);
    const bool toggle=down(config_.toggleKey);
    if (toggle && !previousToggle_) {
        Ped p=PLAYER::PLAYER_PED_ID();
        if (active_) disable(p); else enable(p);
    }
    previousToggle_=toggle;
    if (!active_) return;

    Ped ped=PLAYER::PLAYER_PED_ID();
    if (!ped || !ENTITY::DOES_ENTITY_EXIST(ped)) { active_=false; state_=FlightState::Grounded; return; }
    suppressControls();
    // Очищаем конфликтующую задачу только при первом обнаружении падения,
    // чтобы не прерывать собственную анимацию полёта каждый кадр.
    const bool conflictingFall = PED::GET_PED_PARACHUTE_STATE(ped) > 0 ||
        PED::IS_PED_IN_PARACHUTE_FREE_FALL(ped) || PED::IS_PED_FALLING(ped);
    if (conflictingFall && !fallTaskCleared_) {
        AI::CLEAR_PED_TASKS_IMMEDIATELY(ped);
        fallTaskCleared_=true;
    } else if (!conflictingFall) {
        fallTaskCleared_=false;
    }
    WEAPON::REMOVE_WEAPON_FROM_PED(ped,0xFBAB5776);
    PED::SET_PED_COMPONENT_VARIATION(ped,5,0,0,0);
    PED::SET_PED_CAN_RAGDOLL(ped,false);
    PED::SET_PED_CONFIG_FLAG(ped,362,false);
    PED::SET_PED_CONFIG_FLAG(ped,363,false);
    PED::SET_PED_RESET_FLAG(ped,217,true);
    ENTITY::SET_ENTITY_HAS_GRAVITY(ped,false);

    const bool shift=down(config_.boostKey);
    const bool w=down(config_.forwardKey);
    if (shift && !previousShift_) {
        const auto now=GetTickCount64();
        if (config_.superboostDoubleTap && lastShiftTapMs_ && (now-lastShiftTapMs_)<=
            static_cast<std::uint64_t>(config_.superboostDoubleTapWindow*1000.0f)) {
            superboostLatched_=true;
        }
        lastShiftTapMs_=now;
    }
    previousShift_=shift;
    if (state_==FlightState::Superboost && (!w || !shift)) {
        if (config_.superboostExitOnRelease) { disable(ped); return; }
        superboostLatched_=false;
        superboostReleaseBraking_=true;
        state_=FlightState::Braking;
    }

    const float fwd=(down(config_.forwardKey)?1.0f:0.0f)-
                    (down(config_.backwardKey)?1.0f:0.0f);
    const float side=(down(config_.rightKey)?1.0f:0.0f)-
                     (down(config_.leftKey)?1.0f:0.0f);
    const Vector3 cam=CAM::GET_GAMEPLAY_CAM_ROT(2);
    // Базис движения строится из yaw/pitch игровой камеры: W/S — по взгляду,
    // A/D — боковой стрейф. Pitch ограничен для устойчивой 3D-ориентации.
    const float yaw=cam.z*kRad, pitch=clampf(cam.x,-80.0f,80.0f)*kRad;
    float fx=-std::sin(yaw)*std::cos(pitch), fy=std::cos(yaw)*std::cos(pitch), fz=std::sin(pitch);
    float rx=std::cos(yaw), ry=std::sin(yaw);
    float dx=fx*fwd+rx*side, dy=fy*fwd+ry*side, dz=fz*fwd;
    const float inputLen=length(dx,dy,dz);
    if (inputLen>1.0f) { dx/=inputLen; dy/=inputLen; dz/=inputLen; }

    const FlightState oldState=state_;
    if (state_==FlightState::Takeoff) {
        stateTimer_+=dt;
        if (stateTimer_>=config_.takeoffDuration) { state_=FlightState::Hover; stateTimer_=0.0f; }
    }
    if (state_!=FlightState::Takeoff) {
        if (superboostReleaseBraking_) state_=FlightState::Braking;
        else if (fwd>0.0f && shift && superboostLatched_) state_=FlightState::Superboost;
        else if (fwd>0.0f && shift) state_=FlightState::Boost;
        else if (inputLen>0.01f) state_=FlightState::Hover;
        else if (length(velocity_.x,velocity_.y,velocity_.z)>1.0f) state_=FlightState::Braking;
        else state_=FlightState::Hover;
    }
    if (oldState==FlightState::Boost && state_==FlightState::Superboost) sonicBoomPending_=true;

    float targetSpeed= state_==FlightState::Superboost ? config_.superboostSpeed :
                       state_==FlightState::Boost ? config_.boostSpeed :
                       state_==FlightState::Hover ? config_.hoverSpeed : 0.0f;
    if (state_==FlightState::Braking || state_==FlightState::Takeoff) targetSpeed=0.0f;
    const float rate=(targetSpeed>speed_)?config_.accelerationRate:config_.brakingRate;
    speed_ += (targetSpeed-speed_)*smoothRate(rate,dt);

    // При смене направления скорость не обнуляется: вектор инерции плавно
    // доворачивается к новому курсу, создавая воздушный занос.
    if (inputLen>0.01f && state_!=FlightState::Braking) {
        const float turn=smoothRate(config_.turnRate,dt);
        velocity_.x+=(dx*speed_-velocity_.x)*turn;
        velocity_.y+=(dy*speed_-velocity_.y)*turn;
        velocity_.z+=(dz*speed_-velocity_.z)*turn;
    } else {
        const float brake=smoothRate(config_.brakingRate,dt);
        velocity_.x+=(0.0f-velocity_.x)*brake;
        velocity_.y+=(0.0f-velocity_.y)*brake;
        velocity_.z+=(0.0f-velocity_.z)*brake;
        if (length(velocity_.x,velocity_.y,velocity_.z)<0.6f) {
            velocity_={}; if (state_==FlightState::Braking) state_=FlightState::Hover;
        }
    }

    const float yawDelta=std::remainder(cam.z-yawPrevious_,360.0f);
    yawRate_=dt>0.0001f ? yawDelta/dt : 0.0f;
    yawPrevious_=cam.z;
    const bool high=state_==FlightState::Boost || state_==FlightState::Superboost;
    const float wantedPitch=state_==FlightState::Hover ? -fwd*14.0f :
        high ? clampf(-cam.x,-80.0f,80.0f) : 0.0f;
    // Крен складывается из скорости поворота камеры и бокового ввода A/D.
    const float wantedRoll=clampf((-yawRate_*0.035f)+(side*(high?28.0f:12.0f)),
                                  high?-45.0f:-20.0f,high?45.0f:20.0f);
    bodyPitch_+=(wantedPitch-bodyPitch_)*smoothRate(5.0f,dt);
    bodyRoll_+=(wantedRoll-bodyRoll_)*smoothRate(4.0f,dt);
    const float heading=std::atan2(-velocity_.x,velocity_.y)*kDeg;
    ENTITY::SET_ENTITY_HEADING(ped,heading);
    ENTITY::SET_ENTITY_ROTATION(ped,bodyPitch_,bodyRoll_,heading,2,TRUE);

    // Superboost перемещает педа только после трёх асинхронных capsule sweep-тестов;
    // Hover и Boost используют непрерывную скорость через SET_ENTITY_VELOCITY.
    if (state_==FlightState::Superboost) {
        updateSuperboostSweep(ped,velocity_,dt);
        ENTITY::SET_ENTITY_VELOCITY(ped,velocity_.x*0.1f,velocity_.y*0.1f,velocity_.z*0.1f);
    } else {
        clearSweeps();
        ENTITY::SET_ENTITY_VELOCITY(ped,velocity_.x,velocity_.y,velocity_.z);
    }

    if (state_==FlightState::Hover && inputLen<0.01f) {\n        hoverBobTime_ += dt;\n        const float bob = std::sin(hoverBobTime_ * 2.2f) * 0.045f;\n        const Vector3 pos = ENTITY::GET_ENTITY_COORDS(ped, TRUE);\n        ENTITY::SET_ENTITY_COORDS_NO_OFFSET(ped,pos.x,pos.y,pos.z+bob*dt,FALSE,FALSE,FALSE);\n    } else { hoverBobTime_=0.0f; }\n\n    if (state_==FlightState::Braking && speed_<1.0f &&
        length(velocity_.x,velocity_.y,velocity_.z)<0.6f) {
        speed_=0.0f;
        superboostReleaseBraking_=false;
        state_=FlightState::Hover;
    }
    if (state_==FlightState::Boost || state_==FlightState::Superboost) {
        if (ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped)<0.8f &&
            velocity_.z<=0.05f && speed_>=8.0f) {
            state_=FlightState::Landing; active_=false; landingPending_=true;
            ENTITY::SET_ENTITY_HAS_GRAVITY(ped,true);
            ENTITY::SET_ENTITY_VELOCITY(ped,0.0f,0.0f,0.0f);
        }
    }
}

void FlightController::shutdown() noexcept {
    Ped p=PLAYER::PLAYER_PED_ID();
    if (active_) disable(p);
    active_=false; state_=FlightState::Grounded;
}
} // namespace superman
