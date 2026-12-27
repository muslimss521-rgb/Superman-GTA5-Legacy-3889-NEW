#include "effects/flight_effects_controller.h"

#include <algorithm>
#include <cmath>
#include "main.h"
#include "natives.h"
#ifdef SUPERMAN_LANDING_AUDIO
#include <mmsystem.h>
#endif

// В поставляемой версии SDK от 25.02.2016 этот же натив (0x6C38AF3693A69A91)
// называется _SET_PTFX_ASSET_NEXT_CALL. Заголовки SDK оставляем неизменными.
namespace GRAPHICS {
inline void USE_PARTICLE_FX_ASSET(char* name) { _SET_PTFX_ASSET_NEXT_CALL(name); }
}

namespace superman {
namespace {
constexpr float kRadius = 7.5f;
constexpr const char* kTakeoffDust = "ent_dst_dust";
constexpr const char* kLandingDust = "ent_dst_concrete_large";
constexpr float kWindStartDelay = 0.35f;
constexpr const char* kFlash = "exp_grd_flare";

void push(Entity entity, const Vector3& center, float power, bool pedestrian) {
    if (!entity || !ENTITY::DOES_ENTITY_EXIST(entity)) return;
    const auto p = ENTITY::GET_ENTITY_COORDS(entity, TRUE);
    const float x = p.x - center.x, y = p.y - center.y, z = p.z - center.z;
    const float d2 = x * x + y * y + z * z;
    if (d2 >= kRadius * kRadius || !std::isfinite(d2)) return;
    if (pedestrian) {
        // Пассажир уже получает импульс вместе с машиной.
        if (PED::IS_PED_IN_ANY_VEHICLE(entity, FALSE) || PED::IS_PED_A_PLAYER(entity)) return;
        if (PED::CAN_PED_RAGDOLL(entity))
            PED::SET_PED_TO_RAGDOLL(entity, 450, 900, 0, FALSE, FALSE, FALSE);
    }
    const float magnitude = power * (1.0f - std::sqrt(d2) / kRadius);
    const float horizontal = std::max(0.01f, std::hypot(x, y));
    // Тип 1 даёт разовый импульс. Направление мировое, точка приложения в центре,
    // масштабирование по массе позволяет оттолкнуть и тяжёлый автомобиль.
    ENTITY::APPLY_FORCE_TO_ENTITY(entity, 1, x / horizontal * magnitude,
        y / horizontal * magnitude, magnitude * 0.38f, 0.0f, 0.0f, 0.0f, 0,
        FALSE, FALSE, TRUE, FALSE, TRUE);
}
} // namespace

void FlightEffectsController::initialize(const FlightConfig& config, HMODULE module) {
    module_ = module;
    config_ = config;
    windDelay_ = kWindStartDelay;
    if (config.enabled) {
        STREAMING::REQUEST_NAMED_PTFX_ASSET(const_cast<char*>("core"));
        requested_ = true;
    }
}

void FlightEffectsController::shockwave(Ped player, const Vector3& center) {
    // Пулы перечисляем только в кадре удара, а не для каждого обновления физики.
    // Буфер хранится в контроллере и не занимает стек игровой фибры.
    const int capacity = static_cast<int>(entities_.size());
    const auto apply = [&](int count, float power, bool pedestrian) {
        for (int i = 0; i < std::min(capacity, count); ++i) {
            const Entity target = entities_[static_cast<std::size_t>(i)];
            if (target != player) push(target, center, power, pedestrian);
        }
    };
    apply(worldGetAllVehicles(entities_.data(), capacity), 18.0f, false);
    apply(worldGetAllPeds(entities_.data(), capacity), 10.0f, true);
    apply(worldGetAllObjects(entities_.data(), capacity), 8.0f, false);
}

void FlightEffectsController::releaseCamera() noexcept {
    if (camera_ && CAM::DOES_CAM_EXIST(camera_)) {
        // При передаче управления катсцене нельзя выключать чужую скриптовую камеру.
        if (CAM::GET_RENDERING_CAM() == camera_)
            CAM::RENDER_SCRIPT_CAMS(FALSE, FALSE, 0, TRUE, FALSE);
        CAM::DESTROY_CAM(camera_, FALSE);
    }
    tracking_ = false;
    camera_ = 0;
    fovOffset_ = 0.0f;
}

void FlightEffectsController::updateFov(const FlightFrame& frame, float ratio) {
    if (!config_.dynamicFovEnabled || !frame.active() || config_.fovGain <= 0.0f) {
        if (camera_) releaseCamera();
        return;
    }
    float target = frame.fast() ? config_.fovGain * ratio : 0.0f;
    // Когда штатная камера упирается в склон, расширяем угол обзора.
    // Сохраняем её безопасную позицию, чтобы не заглядывать через стены.
    const bool slow = frame.state == FlightState::Hover && !tracking_;
    if (slow && frame.player && CAM::GET_FOLLOW_PED_CAM_VIEW_MODE() != 4 &&
        (camera_ || CAM::IS_FOLLOW_PED_CAM_ACTIVE())) {
        const auto pos = ENTITY::GET_ENTITY_COORDS(frame.player,TRUE);
        const auto eye = CAM::GET_GAMEPLAY_CAM_COORD();
        const float gap = flight_detail::Vec3{pos.x-eye.x,pos.y-eye.y,pos.z+.45f-eye.z}.length();
        if (std::isfinite(gap) && gap > .1f)
            target = std::min(config_.fovGain,12.f)*std::clamp((1.85f-gap)/.85f,0.f,1.f);
    }
    fovOffset_ += (target - fovOffset_) * (1.0f - std::exp(-6.0f * frame.dt));
    if (!tracking_ && target == 0.0f && fovOffset_ < 0.05f) {
        releaseCamera();
        return;
    }

    // GET_RENDERING_CAM может вернуть -1. SET_CAM_FOV применим только к ручке
    // скриптовой камеры. Создаём своё зеркало, направление мыши читаем из gameplay.
    const bool create = camera_ == 0;
    if (create) {
        if (!CAM::IS_GAMEPLAY_CAM_RENDERING()) return;
        camera_ = CAM::CREATE_CAM(const_cast<char*>("DEFAULT_SCRIPTED_CAMERA"), FALSE);
        if (camera_ <= 0 || !CAM::DOES_CAM_EXIST(camera_)) { camera_ = 0; return; }
    } else if (!CAM::DOES_CAM_EXIST(camera_) || CAM::GET_RENDERING_CAM() != camera_) {
        releaseCamera();
        return;
    }
    CAM::_0x8BBACBF51DA047A8(frame.player); // SET_GAMEPLAY_CAM_FOLLOW_PED_THIS_UPDATE
    auto p = CAM::GET_GAMEPLAY_CAM_COORD();
    const auto r = CAM::GET_GAMEPLAY_CAM_ROT(2);
    const float base = CAM::GET_GAMEPLAY_CAM_FOV();
    // Корень уже перемещён текущим шагом Superboost. Не сглаживаем мировые
    // координаты камеры: даже задержка 0,1 с даёт отставание на 33 метра.
    using flight_detail::Vec3;
    const auto pos = ENTITY::GET_ENTITY_COORDS(frame.player,TRUE);
    const Vec3 anchor{pos.x,pos.y,pos.z+.45f};
    const Vec3 delta = anchor - Vec3{p.x,p.y,p.z};
    if (!std::isfinite(delta.length()) || !std::isfinite(r.x) || !std::isfinite(r.y) ||
        !std::isfinite(r.z) || !std::isfinite(base)) { releaseCamera(); return; }
    constexpr float rad = .01745329252f;
    const float yaw = r.z*rad, pitch = r.x*rad;
    const Vec3 axis{-std::sin(yaw)*std::cos(pitch),std::cos(yaw)*std::cos(pitch),std::sin(pitch)};
    const float depth = delta.dot(axis);
    // Фильтруем только отступы в базисе камеры. При смене знака бокового
    // отставания персонаж остаётся у прицела. В мировых координатах камера
    // сразу повторяет весь шаг полёта, включая перемещение на сверхскорости.
    const Vec3 right{std::cos(yaw),std::sin(yaw),0.f};
    const Vec3 up{std::sin(yaw)*std::sin(pitch),-std::cos(yaw)*std::sin(pitch),std::cos(pitch)};
    // При торможении штатная камера ещё может отставать на десятки метров.
    // Держим ограничение до её возврата, независимо от затухания FOV.
    const bool fastView = frame.fast() || (tracking_ &&
        (frame.state == FlightState::Braking || depth > 5.25f || delta.length() > 6.f));
    if ((fastView || tracking_) && delta.length() > 1.5f && CAM::GET_FOLLOW_PED_CAM_VIEW_MODE() != 4) {
        const float blend = tracking_ ? 1.f - std::exp(-(fastView ? 9.f : 14.f)*frame.dt) : 1.f;
        const float side = delta.dot(right), height = delta.dot(up);
        const float goal = fastView ? std::clamp(depth,1.5f,frame.fast() ? 5.25f : std::max(1.5f,depth_)) : depth;
        depth_ += (goal-depth_)*blend;
        // При приближении стены не оставляем камеру за штатной точкой обзора.
        if (depth > 0.f && depth < 2.f) depth_ = std::min(depth_,depth);
        lateral_ += ((fastView ? std::clamp(side,-.18f,.18f) : side)-lateral_)*blend;
        vertical_ += ((fastView ? std::clamp(height,-.45f,.45f) : height)-vertical_)*blend;
        const Vec3 corrected = anchor-axis*depth_-right*lateral_-up*vertical_;
        p.x = corrected.x;
        p.y = corrected.y;
        p.z = corrected.z;
        tracking_ = fastView || (std::abs(depth-depth_) + std::abs(side-lateral_) +
                                 std::abs(height-vertical_) > .01f);
    } else {
        tracking_ = false;
    }
    CAM::SET_CAM_COORD(camera_, p.x, p.y, p.z);
    CAM::SET_CAM_ROT(camera_, r.x, r.y, r.z, 2);
    CAM::SET_CAM_FOV(camera_, std::clamp(base + fovOffset_, 10.0f, 110.0f));
    if (create) {
        CAM::SET_CAM_ACTIVE(camera_, TRUE);
        CAM::RENDER_SCRIPT_CAMS(TRUE, FALSE, 0, TRUE, FALSE);
    }
}

void FlightEffectsController::setShake(Shake kind, float intensity) {
    if (!config_.cameraShakeEnabled) kind = Shake::Off;
    if (kind != shake_) {
        if (ownsShake_) CAM::STOP_GAMEPLAY_CAM_SHAKING(TRUE);
        if (camera_ && CAM::IS_CAM_SHAKING(camera_)) CAM::STOP_CAM_SHAKING(camera_, TRUE);
        ownsShake_ = false;
        shake_ = kind;
    }
    if (kind == Shake::Off) return;
    const char* name = kind == Shake::Dive ? "SKY_DIVING_SHAKE" :
                       kind == Shake::Lift ? "DAMPED_HAND_SHAKE" : "SMALL_EXPLOSION_SHAKE";
    // Штатная камера задаёт направление обзора. Не трясём её одновременно
    // со скриптовой, иначе шум снова попадает в расчёт курса и крена.
    if (camera_ && ownsShake_) {
        CAM::STOP_GAMEPLAY_CAM_SHAKING(TRUE);
        ownsShake_ = false;
    }
    if (!camera_ && !CAM::IS_GAMEPLAY_CAM_SHAKING()) {
        CAM::SHAKE_GAMEPLAY_CAM(const_cast<char*>(name), intensity);
        ownsShake_ = true;
    }
    if (ownsShake_) CAM::SET_GAMEPLAY_CAM_SHAKE_AMPLITUDE(intensity);
    if (camera_) {
        if (!CAM::IS_CAM_SHAKING(camera_))
            CAM::SHAKE_CAM(camera_, const_cast<char*>(name), intensity);
        CAM::SET_CAM_SHAKE_AMPLITUDE(camera_, intensity);
    }
}

void FlightEffectsController::updateWind(bool fast, float dt) {
    // Локальный звук ветра. Направление и силу ветра всей карты не меняем.
    windDelay_ = std::max(0.0f, windDelay_ - dt);
    if (wind_ >= 0 && (!fast || AUDIO::HAS_SOUND_FINISHED(wind_))) {
        if (!fast) AUDIO::STOP_SOUND(wind_);
        AUDIO::RELEASE_SOUND_ID(wind_);
        wind_ = -1;
    }
    // Ветер только при устойчивом разгоне. Взлёт и короткий первый тап
    // Shift не должны запускать или перезапускать звуковую дорожку.
    if (!fast) { windDelay_ = kWindStartDelay; return; }
    if (wind_ == -1 && windDelay_ <= 0.0f) {
        wind_ = AUDIO::GET_SOUND_ID();
        if (wind_ >= 0)
            AUDIO::PLAY_SOUND_FRONTEND(wind_, const_cast<char*>("WIND"),
                                      const_cast<char*>("EXTREME_01_SOUNDSET"), TRUE);
        windDelay_ = 0.5f;
    }
}

void FlightEffectsController::updateParticles(const FlightFrame& frame, float ratio) {
    const bool wantTrail = frame.fast() && config_.airTrailEnabled && frame.speed > 1.0f;
    if (!wantTrail && trail_) {
        GRAPHICS::STOP_PARTICLE_FX_LOOPED(trail_, TRUE);
        trail_ = 0;
        trailDelay_ = 0.0f;
    }
    bool queued = false;
    for (const auto& b : bursts_) queued |= b.name != nullptr;
    if (!queued && !wantTrail) return;
    if (!STREAMING::HAS_NAMED_PTFX_ASSET_LOADED(const_cast<char*>("core"))) {
        STREAMING::REQUEST_NAMED_PTFX_ASSET(const_cast<char*>("core"));
        // Оставляем мировые координаты события, но не рисуем давно устаревшие вспышки.
        for (auto& b : bursts_) if (b.name && (b.ttl -= frame.dt) <= 0.0f) b = {};
        return;
    }
    for (auto& b : bursts_) {
        if (!b.name) continue;
        // Выбор словаря действует на один следующий запуск PTFX.
        GRAPHICS::USE_PARTICLE_FX_ASSET(const_cast<char*>("core"));
        GRAPHICS::START_PARTICLE_FX_NON_LOOPED_AT_COORD(const_cast<char*>(b.name),
            b.position.x, b.position.y, b.position.z, 0.0f, 0.0f, 0.0f, b.scale,
            FALSE, FALSE, FALSE);
        b = {};
    }
    if (!wantTrail) return;
    trailDelay_ -= frame.dt;
    if (trail_ && !GRAPHICS::DOES_PARTICLE_FX_LOOPED_EXIST(trail_)) trail_ = 0;
    if (!trail_ && trailDelay_ <= 0.0f) {
        GRAPHICS::USE_PARTICLE_FX_ASSET(const_cast<char*>("core"));
        trail_ = GRAPHICS::START_PARTICLE_FX_LOOPED_ON_ENTITY(
            const_cast<char*>("ped_parachute_trail"), frame.player, 0.0f, -0.5f, 0.05f,
            0.0f, 0.0f, 0.0f, 0.5f, FALSE, FALSE, FALSE);
        trailDelay_ = 0.35f;
    }
    if (trail_) GRAPHICS::SET_PARTICLE_FX_LOOPED_SCALE(trail_, 0.30f + 0.65f * ratio);
}

void FlightEffectsController::update(const FlightFrame& frame) {
    if (!config_.enabled) return;
    const bool landing = frame.state == FlightState::Landing && config_.landingShockwaveEnabled;
    const bool boom = frame.state == FlightState::Superboost && frame.sonicBoom && config_.sonicBoomEnabled;
    if (frame.active()) impactTime_ = 0.0f;
    else impactTime_ = std::max(0.0f, impactTime_ - frame.dt);
    if ((frame.tookOff || landing || boom) && frame.player && ENTITY::DOES_ENTITY_EXIST(frame.player)) {
        const auto center = ENTITY::GET_ENTITY_COORDS(frame.player, TRUE);
        auto feet = center;
        feet.z -= 0.9f;
        // На старте только пыль. Разрушение бетона оставляем для удара о землю.
        if (frame.tookOff) bursts_[0] = {kTakeoffDust, feet, 0.9f, 0.5f};
        if (boom) {
            AUDIO::PLAY_SOUND_FRONTEND(-1, const_cast<char*>("FocusIn"),
                                       const_cast<char*>("HintCamSounds"), TRUE);
            bursts_[1] = {kFlash, center, 1.2f, 0.5f};
        }
        if (landing) {
#ifdef SUPERMAN_LANDING_AUDIO
            // PCM встроен в ASI. Вызов не блокирует игровой тик и при ошибке
            // не подменяет удар стандартным звуком уведомления Windows.
            if (module_) PlaySoundW(MAKEINTRESOURCEW(101), module_,
                SND_RESOURCE | SND_ASYNC | SND_NODEFAULT | SND_NOSTOP);
#endif
            bursts_[2] = {kLandingDust, feet, 1.8f, 0.5f};
            impactTime_ = 0.20f;
            shockwave(frame.player, center);
        }
    }
    const float ratio = std::clamp(frame.speed / config_.superboostSpeed, 0.0f, 1.0f);
    updateFov(frame, ratio);
    if (impactTime_ > 0.0f) setShake(Shake::Impact, 0.65f);
    else if (frame.state == FlightState::Takeoff) setShake(Shake::Lift, 0.12f);
    else if (frame.fast() && frame.speed > 0.1f) setShake(Shake::Dive, 0.05f + 0.30f * ratio);
    else setShake(Shake::Off, 0.0f);
    updateWind(config_.windEnabled && frame.fast() && frame.speed > 1.0f, frame.dt);
    updateParticles(frame, ratio);
}

void FlightEffectsController::shutdown() noexcept {
    setShake(Shake::Off, 0.0f);
    releaseCamera();
    updateWind(false, 0.0f);
    if (trail_) GRAPHICS::STOP_PARTICLE_FX_LOOPED(trail_, TRUE);
    if (requested_) STREAMING::_REMOVE_NAMED_PTFX_ASSET(const_cast<char*>("core"));
    requested_ = false;
    trail_ = 0;
    bursts_ = {};
    impactTime_ = trailDelay_ = 0.0f;
}
} // namespace superman
