#include "effects/flight_effects_controller.h"

#include <algorithm>
#include <cmath>

#include "main.h"
#include "natives.h"

namespace superman {
namespace {
constexpr float kNormalFov = 60.0f;
constexpr float kBoostFov = 72.0f;
char kCoreAsset[] = "core";
char kSonicShake[] = "SMALL_EXPLOSION_SHAKE";
char kDiveShake[] = "SKY_DIVING_SHAKE";
char kLandingSound[] = "5_SEC_WARNING";
char kLandingSoundSet[] = "HUD_MINI_GAME_SOUNDSET";
char kSonicSound[] = "FocusIn";
char kSonicSoundSet[] = "HintCamSounds";
char kTakeoffDust[] = "ent_dst_concrete_large";
char kLandingDust[] = "ent_dst_concrete_large";
char kSonicFlash[] = "exp_grd_flare";
char kAirTrailFx[] = "veh_rocket_boost";

// В SDK Alexander Blade запрос/проверка именованного PTFX находятся в STREAMING.
// USE_PARTICLE_FX_ASSET отсутствует в этой редакции заголовка, поэтому вызываем
// его штатный hash через invoke, а не несуществующий wrapper.
void requestCorePtfx() {
    STREAMING::REQUEST_NAMED_PTFX_ASSET(kCoreAsset);
}
bool corePtfxLoaded() {
    return STREAMING::HAS_NAMED_PTFX_ASSET_LOADED(kCoreAsset) != FALSE;
}
void activateCorePtfx() {
    invoke<Void>(0x6C38AF3693A69A91ULL, kCoreAsset);
}
void spawnDustAt(const Vector3& position, float scale) {
    activateCorePtfx();
    GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(
        kLandingDust, position.x, position.y, position.z - 0.85f,
        0.0f, 0.0f, 0.0f, scale, FALSE, FALSE, FALSE);
}
void applyRadialForce(Entity entity, const Vector3& center,
                      float radius, float forceMagnitude, float upFactor) {
    if (!entity || !ENTITY::DOES_ENTITY_EXIST(entity)) return;
    const Vector3 position = ENTITY::GET_ENTITY_COORDS(entity, TRUE);
    const float dx = position.x - center.x;
    const float dy = position.y - center.y;
    const float dz = position.z - center.z;
    const float distanceSquared = dx*dx + dy*dy + dz*dz;
    if (distanceSquared < 0.01f || distanceSquared > radius*radius) return;

    const float distance = std::sqrt(distanceSquared);
    const float falloff = 1.0f - distance / radius;
    const float force = forceMagnitude * falloff;
    ENTITY::APPLY_FORCE_TO_ENTITY(entity, 1,
        dx / distance * force, dy / distance * force,
        std::max(0.5f, force * upFactor),
        0.0f, 0.0f, 0.0f, 0, FALSE, TRUE, TRUE, FALSE, TRUE);
}
} // namespace

void FlightEffectsController::initialize(bool cameraShake, bool landingShockwave,
                                         bool sonicBoom) noexcept {
    enabled_ = true;
    cameraShakeEnabled_ = cameraShake;
    landingShockwaveEnabled_ = landingShockwave;
    sonicBoomEnabled_ = sonicBoom;
    previousState_ = FlightState::Grounded;
    requestCorePtfx();
}

void FlightEffectsController::update(Ped player, FlightState state, float speed) {
    if (!enabled_ || !player || !ENTITY::DOES_ENTITY_EXIST(player)) {
        if (cameraShakeEnabled_) CAM::STOP_GAMEPLAY_CAM_SHAKING(TRUE);
        previousState_ = state;
        return;
    }

    // Если core ещё загружается, не теряем одноразовые эффекты взлёта,
    // звукового барьера и приземления: воспроизводим их после загрузки.
    if (takeoffDustPending_ || sonicFlashPending_ || landingDustPending_) {
        requestCorePtfx();
        if (corePtfxLoaded()) {
            if (takeoffDustPending_) {
                activateCorePtfx();
                GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(
                    kTakeoffDust, pendingTakeoffPosition_.x,
                    pendingTakeoffPosition_.y, pendingTakeoffPosition_.z - 0.8f,
                    0.0f, 0.0f, 0.0f, 0.9f, FALSE, FALSE, FALSE);
                takeoffDustPending_ = false;
            }
            if (sonicFlashPending_) {
                activateCorePtfx();
                GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(
                    kSonicFlash, pendingSonicPosition_.x, pendingSonicPosition_.y,
                    pendingSonicPosition_.z, 0.0f, 0.0f, 0.0f, 1.2f,
                    FALSE, FALSE, FALSE);
                sonicFlashPending_ = false;
            }
            if (landingDustPending_) {
                spawnDustAt(pendingLandingPosition_, 1.8f);
                landingDustPending_ = false;
            }
        }
    }

    const bool fast = state == FlightState::Boost ||
                      state == FlightState::Superboost;
    if (fast) {
        const float ratio = std::clamp(speed / 333.3333f, 0.0f, 1.0f);
        requestCorePtfx();
        if (airTrailFx_ == -1 && corePtfxLoaded()) {
            activateCorePtfx();
            airTrailFx_ = GRAPHICS::START_PARTICLE_FX_LOOPED_ON_ENTITY(
                kAirTrailFx, player, 0.0f, 0.0f, -0.55f,
                0.0f, 0.0f, 0.0f, 0.75f, FALSE, FALSE, FALSE);
        }
        const Cam renderingCam = CAM::GET_RENDERING_CAM();
        if (renderingCam != 0)
            CAM::SET_CAM_FOV(renderingCam,
                kNormalFov + (kBoostFov - kNormalFov) * ratio);
        if (cameraShakeEnabled_) {
            if (!CAM::IS_GAMEPLAY_CAM_SHAKING())
                CAM::SHAKE_GAMEPLAY_CAM(kDiveShake, 0.05f + ratio * 0.30f);
            CAM::SET_GAMEPLAY_CAM_SHAKE_AMPLITUDE(0.05f + ratio * 0.30f);
        }
    } else {
        if (airTrailFx_ != -1) {
            GRAPHICS::STOP_PARTICLE_FX_LOOPED(airTrailFx_, TRUE);
            airTrailFx_ = -1;
        }
        const Cam renderingCam = CAM::GET_RENDERING_CAM();
        if (renderingCam != 0) CAM::SET_CAM_FOV(renderingCam, kNormalFov);

        // Короткая тряска сохраняется на протяжении Takeoff (0.28 с),
        // а не выключается следующим тиком после первого импульса.
        if (cameraShakeEnabled_ && state == FlightState::Takeoff) {
            if (!CAM::IS_GAMEPLAY_CAM_SHAKING())
                CAM::SHAKE_GAMEPLAY_CAM(kSonicShake, 0.12f);
            CAM::SET_GAMEPLAY_CAM_SHAKE_AMPLITUDE(0.12f);
        } else {
            CAM::STOP_GAMEPLAY_CAM_SHAKING(TRUE);
        }
    }

    if (state == FlightState::Takeoff && previousState_ != FlightState::Takeoff)
        onTakeoff(player);
    previousState_ = state;
}

void FlightEffectsController::onTakeoff(Ped player) {
    if (!enabled_ || !player || !ENTITY::DOES_ENTITY_EXIST(player)) return;
    pendingTakeoffPosition_ = ENTITY::GET_ENTITY_COORDS(player, TRUE);
    requestCorePtfx();
    if (corePtfxLoaded()) {
        activateCorePtfx();
        GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(
            kTakeoffDust, pendingTakeoffPosition_.x, pendingTakeoffPosition_.y,
            pendingTakeoffPosition_.z - 0.8f, 0.0f, 0.0f, 0.0f,
            0.9f, FALSE, FALSE, FALSE);
    } else {
        takeoffDustPending_ = true;
    }
    if (cameraShakeEnabled_)
        CAM::SHAKE_GAMEPLAY_CAM(kSonicShake, 0.12f);
}

void FlightEffectsController::onSonicBoom(Ped player) {
    if (!enabled_ || !sonicBoomEnabled_ ||
        !player || !ENTITY::DOES_ENTITY_EXIST(player)) return;

    AUDIO::PLAY_SOUND_FRONTEND(-1, kSonicSound, kSonicSoundSet, TRUE);
    pendingSonicPosition_ = ENTITY::GET_ENTITY_COORDS(player, TRUE);
    requestCorePtfx();
    if (corePtfxLoaded()) {
        activateCorePtfx();
        GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(
            kSonicFlash, pendingSonicPosition_.x, pendingSonicPosition_.y,
            pendingSonicPosition_.z, 0.0f, 0.0f, 0.0f, 1.2f,
            FALSE, FALSE, FALSE);
    } else {
        sonicFlashPending_ = true;
    }
    if (cameraShakeEnabled_)
        CAM::SHAKE_GAMEPLAY_CAM(kSonicShake, 0.35f);
}

void FlightEffectsController::onLanding(Ped player) {
    if (!enabled_ || !landingShockwaveEnabled_ ||
        !player || !ENTITY::DOES_ENTITY_EXIST(player)) return;

    const Vector3 center = ENTITY::GET_ENTITY_COORDS(player, TRUE);
    pendingLandingPosition_ = center;
    requestCorePtfx();
    if (corePtfxLoaded()) spawnDustAt(center, 1.8f);
    else landingDustPending_ = true;

    if (cameraShakeEnabled_)
        CAM::SHAKE_GAMEPLAY_CAM(kSonicShake, 0.65f);
    AUDIO::PLAY_SOUND_FRONTEND(-1, kLandingSound, kLandingSoundSet, TRUE);

    Vehicle vehicles[128]{};
    const int vehicleCount = worldGetAllVehicles(vehicles, 128);
    for (int i = 0; i < vehicleCount && i < 128; ++i)
        applyRadialForce(vehicles[i], center, 7.5f, 18.0f, 0.35f);

    Ped peds[128]{};
    const int pedCount = worldGetAllPeds(peds, 128);
    for (int i = 0; i < pedCount && i < 128; ++i) {
        if (peds[i] != player)
            applyRadialForce(peds[i], center, 7.5f, 10.0f, 0.45f);
    }

    Object objects[128]{};
    const int objectCount = worldGetAllObjects(objects, 128);
    for (int i = 0; i < objectCount && i < 128; ++i)
        applyRadialForce(objects[i], center, 7.0f, 12.0f, 0.25f);
}

void FlightEffectsController::shutdown() noexcept {
    if (airTrailFx_ != -1) {
        GRAPHICS::STOP_PARTICLE_FX_LOOPED(airTrailFx_, TRUE);
        airTrailFx_ = -1;
    }
    CAM::STOP_GAMEPLAY_CAM_SHAKING(TRUE);
    const Cam renderingCam = CAM::GET_RENDERING_CAM();
    if (renderingCam != 0) CAM::SET_CAM_FOV(renderingCam, kNormalFov);
    takeoffDustPending_ = false;
    sonicFlashPending_ = false;
    landingDustPending_ = false;
    previousState_ = FlightState::Grounded;
}
}
