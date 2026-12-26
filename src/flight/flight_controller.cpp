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
constexpr float kSweepSupportSpeed = 0.10f;

float clampf(float value, float lo, float hi) {
    return std::max(lo, std::min(value, hi));
}
float length(float x, float y, float z) {
    return std::sqrt(x*x + y*y + z*z);
}
float smoothRate(float rate, float dt) {
    // 1-exp(-rate*dt) обеспечивает одинаковое поведение при разном FPS.
    return 1.0f - std::exp(-rate * clampf(dt, 0.0f, 0.05f));
}
bool keyDown(int key) {
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}
void suppressControls() {
    constexpr int controls[] = {144,145,21,22,36,44,140,141,142};
    for (const int control : controls)
        CONTROLS::DISABLE_CONTROL_ACTION(0, control, TRUE);
}
} // namespace

void FlightController::initialize(const FlightConfig& config) {
    config_ = config;
    configured_ = true;
}

void FlightController::clearSweeps() noexcept {
    for (auto& sweep : sweeps_) sweep = Sweep{};
    sweepInFlight_ = false;
}

void FlightController::enable(Ped ped) {
    if (!config_.enabled || ped == 0 || !ENTITY::DOES_ENTITY_EXIST(ped)) return;

    active_ = true;
    const bool airborne = ENTITY::IS_ENTITY_IN_AIR(ped) ||
        ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped) > 1.25f;

    state_ = airborne ? FlightState::Hover : FlightState::Takeoff;
    stateTimer_ = 0.0f;
    speed_ = 0.0f;
    velocity_ = {};
    superboostLatched_ = false;
    superboostReleaseBraking_ = false;
    shiftTapPrimed_ = false;
    lastShiftTapMs_ = 0;
    previousShift_ = keyDown(config_.boostKey);
    takeoffStarted_ = !airborne;
    fallTaskCleared_ = false;
    hoverBobTime_ = 0.0f;
    clearSweeps();

    const Vector3 cam = CAM::GET_GAMEPLAY_CAM_ROT(2);
    yawPrevious_ = cam.z;
    bodyYaw_ = cam.z;
    bodyPitch_ = 0.0f;
    bodyRoll_ = 0.0f;

    WEAPON::REMOVE_WEAPON_FROM_PED(ped, 0xFBAB5776);
    PED::SET_PED_COMPONENT_VARIATION(ped, 5, 0, 0, 0);
    PED::SET_PED_CAN_RAGDOLL(ped, FALSE);
    PED::SET_PED_CONFIG_FLAG(ped, 362, FALSE);
    PED::SET_PED_CONFIG_FLAG(ped, 363, FALSE);
    PED::SET_PED_RESET_FLAG(ped, 217, TRUE);
    ENTITY::SET_ENTITY_HAS_GRAVITY(ped, FALSE);

    if (takeoffStarted_) {
        // Короткий импульс взлёта. Гравитация выключена на время полёта,
        // поэтому импульс удерживается до завершения Takeoff.
        velocity_.z = config_.takeoffImpulse;
        ENTITY::SET_ENTITY_VELOCITY(ped, 0.0f, 0.0f, config_.takeoffImpulse);
    } else {
        // При активации в воздухе стабилизируем вертикальную скорость.
        ENTITY::SET_ENTITY_VELOCITY(ped, 0.0f, 0.0f, 0.0f);
    }
}

void FlightController::disable(Ped ped) noexcept {
    if (ped && ENTITY::DOES_ENTITY_EXIST(ped)) {
        const Vector3 rotation = ENTITY::GET_ENTITY_ROTATION(ped, 2);
        // При отключении оставляем только текущий курс, Pitch и Roll сбрасываем.
        ENTITY::SET_ENTITY_ROTATION(ped, 0.0f, 0.0f, rotation.z, 2, TRUE);
        ENTITY::SET_ENTITY_HAS_GRAVITY(ped, TRUE);
        // Не переносим скорость Superboost в обычную физику GTA после выключения: \n        // иначе пед может продолжить неконтролируемый полёт и пройти сквозь объекты.\n        ENTITY::SET_ENTITY_VELOCITY(ped, 0.0f, 0.0f, 0.0f);
        PED::SET_PED_CAN_RAGDOLL(ped, TRUE);
        PED::SET_PED_CONFIG_FLAG(ped, 362, FALSE);
        PED::SET_PED_CONFIG_FLAG(ped, 363, FALSE);
    }

    active_ = false;
    state_ = FlightState::Grounded;
    speed_ = 0.0f;
    bodyPitch_ = 0.0f;
    bodyRoll_ = 0.0f;
    fallTaskCleared_ = false;
    takeoffStarted_ = false;
    velocity_ = {};
    superboostLatched_ = false;
    superboostReleaseBraking_ = false;
    shiftTapPrimed_ = false;
    stateTimer_ = 0.0f;
    clearSweeps();
}

bool FlightController::consumeSonicBoom() noexcept {
    const bool result = sonicBoomPending_;
    sonicBoomPending_ = false;
    return result;
}

bool FlightController::consumeLandingImpact() noexcept {
    const bool result = landingPending_;
    landingPending_ = false;
    if (result && state_ == FlightState::Landing) {
        // Runtime сначала успевает обработать кадр Landing и вызвать эффект,
        // после чего состояние становится Grounded.
        state_ = FlightState::Grounded;
        speed_ = 0.0f;
        active_ = false;
    }
    return result;
}

bool FlightController::updateSuperboostSweep(Ped ped, const Vec3& displacement, float dt) {
    if (!sweepInFlight_) {
        const Vector3 origin = ENTITY::GET_ENTITY_COORDS(ped, TRUE);
        pendingStart_ = {origin.x, origin.y, origin.z};
        pendingTarget_ = {
            origin.x + displacement.x * dt,
            origin.y + displacement.y * dt,
            origin.z + displacement.z * dt
        };

        // Три капсулы проходят параллельно на высоте лодыжек, корпуса и головы.
        // Асинхронный тест не двигает педа, пока все три результата не готовы.
        for (int i = 0; i < 3; ++i) {
            const int handle = invoke<int>(kSweepStartHash,
                origin.x, origin.y, origin.z + kSweepHeights[i],
                pendingTarget_.x, pendingTarget_.y, pendingTarget_.z + kSweepHeights[i],
                config_.superboostCollisionRadius, 511, ped, 7);
            sweeps_[i].handle = handle;
            sweeps_[i].complete = (handle == 0);
            sweeps_[i].hit = false;
            sweeps_[i].failed = (handle == 0);
        }
        sweepInFlight_ = true;
        return false;
    }

    bool allComplete = true;
    bool anyHit = false;
    bool anyFailed = false;
    bool groundSurfaceHit = false;
    const float heightBeforeSweep = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped);
    const float directionZ = speed_ > kEpsilon ? velocity_.z / speed_ : 0.0f;
    float nearestSafeDistance = 1.0e9f;

    const float moveX = pendingTarget_.x - pendingStart_.x;
    const float moveY = pendingTarget_.y - pendingStart_.y;
    const float moveZ = pendingTarget_.z - pendingStart_.z;
    const float segmentLength = length(moveX, moveY, moveZ);

    for (int i = 0; i < 3; ++i) {
        Sweep& sweep = sweeps_[i];
        if (sweep.handle == 0) {
            anyFailed = true;
            continue;
        }

        if (!sweep.complete) {
            BOOL hit = FALSE;
            Vector3 hitPosition{};
            Vector3 hitNormal{};
            Entity hitEntity = 0;
            const int result = invoke<int>(kSweepResultHash, sweep.handle,
                &hit, &hitPosition, &hitNormal, &hitEntity);
            if (result == 1) {
                allComplete = false;
                continue;
            }
            sweep.complete = true;
            sweep.failed = (result != 2);
            sweep.hit = (result == 2 && hit != FALSE);
            sweep.position = hitPosition;
            sweep.normal = hitNormal;
        }

        if (sweep.failed) anyFailed = true;

        if (sweep.hit) {
            anyHit = true;
            if (sweep.normal.z > 0.55f) groundSurfaceHit = true;
            if (segmentLength > kEpsilon) {
                // Возвращаем hit point к исходной высоте центра педа.
                const float hitX = sweep.position.x - pendingStart_.x;
                const float hitY = sweep.position.y - pendingStart_.y;
                const float hitZ = sweep.position.z - kSweepHeights[i] - pendingStart_.z;
                const float projected = (hitX * moveX + hitY * moveY + hitZ * moveZ)
                    / segmentLength;
                nearestSafeDistance = std::min(nearestSafeDistance,
                    std::max(0.0f, projected - config_.collisionClearance));
            }
        }
    }

    if (!allComplete) return false;

    // При недействительном handle/result запрещаем непроверенный телепорт.
    if (anyFailed) {
        velocity_ = {};
        speed_ = 0.0f;
        superboostLatched_ = false;
        state_ = FlightState::Hover;
        clearSweeps();
        return true;
    }

    if (anyHit) {
        const float fraction = segmentLength > kEpsilon
            ? clampf(nearestSafeDistance / segmentLength, 0.0f, 1.0f) : 0.0f;
        const Vector3 safePosition{
            pendingStart_.x + moveX * fraction,
            pendingStart_.y + moveY * fraction,
            pendingStart_.z + moveZ * fraction
        };
        ENTITY::SET_ENTITY_COORDS_NO_OFFSET(ped, safePosition.x, safePosition.y,
            safePosition.z, FALSE, FALSE, FALSE);

        const bool groundContact = groundSurfaceHit &&
            heightBeforeSweep <= 1.25f && directionZ <= 0.05f;

        velocity_ = {};
        speed_ = 0.0f;
        superboostLatched_ = false;

        if (groundContact) {
            state_ = FlightState::Landing;
            active_ = false;
            landingPending_ = true;
            ENTITY::SET_ENTITY_HAS_GRAVITY(ped, TRUE);
            PED::SET_PED_CAN_RAGDOLL(ped, TRUE);
            const Vector3 landingRotation = ENTITY::GET_ENTITY_ROTATION(ped, 2);
            ENTITY::SET_ENTITY_ROTATION(ped, 0.0f, 0.0f, landingRotation.z, 2, TRUE);
            bodyPitch_ = 0.0f;
            bodyRoll_ = 0.0f;
        } else {
            // Стена: безопасная остановка перед препятствием и возврат в Hover.
            state_ = FlightState::Hover;
        }
    } else {
        // Только после успешного sweep шагаем к проверенной точке.
        ENTITY::SET_ENTITY_COORDS_NO_OFFSET(ped, pendingTarget_.x,
            pendingTarget_.y, pendingTarget_.z, FALSE, FALSE, FALSE);
    }

    clearSweeps();
    return true;
}

void FlightController::update(float deltaSeconds) {
    if (!configured_) return;

    const float dt = clampf(deltaSeconds, 0.0f, 0.05f);
    const FlightState stateBeforeInput = state_;
    const bool toggle = keyDown(config_.toggleKey);
    if (toggle && !previousToggle_) {
        const Ped player = PLAYER::PLAYER_PED_ID();
        if (active_) disable(player);
        else enable(player);
    }
    previousToggle_ = toggle;
    if (!active_) return;

    const Ped ped = PLAYER::PLAYER_PED_ID();
    if (!ped || !ENTITY::DOES_ENTITY_EXIST(ped)) {
        active_ = false;
        state_ = FlightState::Grounded;
        return;
    }

    suppressControls();

    // Удаляем парашют и подавляем конфликтующие состояния RAGE каждый кадр.
    const bool fallingConflict = PED::GET_PED_PARACHUTE_STATE(ped) > 0 ||
        PED::IS_PED_IN_PARACHUTE_FREE_FALL(ped) || PED::IS_PED_FALLING(ped);
    if (fallingConflict && !fallTaskCleared_) {
        AI::CLEAR_PED_TASKS_IMMEDIATELY(ped);
        fallTaskCleared_ = true;
    } else if (!fallingConflict) {
        fallTaskCleared_ = false;
    }
    WEAPON::REMOVE_WEAPON_FROM_PED(ped, 0xFBAB5776);
    PED::SET_PED_COMPONENT_VARIATION(ped, 5, 0, 0, 0);
    PED::SET_PED_CAN_RAGDOLL(ped, FALSE);
    PED::SET_PED_CONFIG_FLAG(ped, 362, FALSE);
    PED::SET_PED_CONFIG_FLAG(ped, 363, FALSE);
    PED::SET_PED_RESET_FLAG(ped, 217, TRUE);
    ENTITY::SET_ENTITY_HAS_GRAVITY(ped, FALSE);

    const bool shift = keyDown(config_.boostKey);
    const bool forwardKey = keyDown(config_.forwardKey);
    if (shift && !previousShift_) {
        const std::uint64_t now = GetTickCount64();
        const std::uint64_t window = static_cast<std::uint64_t>(
            config_.superboostDoubleTapWindow * 1000.0f);
        const bool secondTap = config_.superboostDoubleTap && forwardKey &&
            shiftTapPrimed_ && lastShiftTapMs_ != 0 && now - lastShiftTapMs_ <= window;
        if (secondTap) {
            superboostLatched_ = true;
            shiftTapPrimed_ = false;
        } else {
            shiftTapPrimed_ = forwardKey;
        }
        lastShiftTapMs_ = now;
    }
    previousShift_ = shift;

    if (state_ == FlightState::Superboost && (!forwardKey || !shift)) {
        if (config_.superboostExitOnRelease) {
            disable(ped);
            return;
        }
        superboostLatched_ = false;
        superboostReleaseBraking_ = true;
        state_ = FlightState::Braking;
        clearSweeps();
    }

    const float forwardInput =
        (keyDown(config_.forwardKey) ? 1.0f : 0.0f) -
        (keyDown(config_.backwardKey) ? 1.0f : 0.0f);
    const float lateralInput =
        (keyDown(config_.rightKey) ? 1.0f : 0.0f) -
        (keyDown(config_.leftKey) ? 1.0f : 0.0f);

    const Vector3 camera = CAM::GET_GAMEPLAY_CAM_ROT(2);
    const float camYaw = camera.z * kRad;
    // GTA использует отрицательный X pitch камеры при взгляде вверх.
    const float camPitchDegrees = clampf(-camera.x, -89.0f, 89.0f);
    const float camPitch = camPitchDegrees * kRad;

    float forwardX = -std::sin(camYaw) * std::cos(camPitch);
    float forwardY =  std::cos(camYaw) * std::cos(camPitch);
    float forwardZ =  std::sin(camPitch);
    const float rightX = std::cos(camYaw);
    const float rightY = std::sin(camYaw);

    float directionX = forwardX * forwardInput + rightX * lateralInput;
    float directionY = forwardY * forwardInput + rightY * lateralInput;
    float directionZ = forwardZ * forwardInput;
    const float inputLength = length(directionX, directionY, directionZ);
    if (inputLength > 1.0f) {
        directionX /= inputLength;
        directionY /= inputLength;
        directionZ /= inputLength;
    }

    if (state_ == FlightState::Takeoff) {
        stateTimer_ += dt;
        // Импульс 11 м/с назначен один раз в enable(), а не повторяется каждый кадр.
        if (stateTimer_ >= config_.takeoffDuration) {
            state_ = FlightState::Hover;
            stateTimer_ = 0.0f;
            takeoffStarted_ = false;
        }
    } else if (superboostReleaseBraking_) {
        state_ = FlightState::Braking;
    } else if (forwardInput > 0.0f && shift && superboostLatched_) {
        state_ = FlightState::Superboost;
    } else if (forwardInput > 0.0f && shift) {
        state_ = FlightState::Boost;
    } else if (inputLength > 0.01f) {
        state_ = FlightState::Hover;
    } else if (length(velocity_.x, velocity_.y, velocity_.z) > 0.6f) {
        state_ = FlightState::Braking;
    } else {
        state_ = FlightState::Hover;
    }

    // Sonic Boom запускается именно при фактическом входе в Superboost,
    // а не просто при нажатии второго Shift во время Takeoff/другой фазы.
    if (state_ == FlightState::Superboost && stateBeforeInput != FlightState::Superboost) {
        sonicBoomPending_ = true;
    }

    // При входе в Braking фиксируем профиль затухания по состоянию,
    // из которого вышли: Hover использует более вязкое торможение,
    // Boost/Superboost сохраняют более длинную воздушную инерцию.
    if (state_ == FlightState::Braking && stateBeforeInput != FlightState::Braking) {
        const bool wasFast = stateBeforeInput == FlightState::Boost ||
                             stateBeforeInput == FlightState::Superboost ||
                             superboostReleaseBraking_;
        brakingDragRate_ = wasFast ? config_.boostDragRate : config_.hoverDragRate;
    }

    const bool hasDirectionalInput = inputLength > 0.01f;
    const float targetSpeed =
        state_ == FlightState::Superboost ? config_.superboostSpeed :
        state_ == FlightState::Boost ? config_.boostSpeed :
        (state_ == FlightState::Hover && hasDirectionalInput) ? config_.hoverSpeed :
        0.0f;

    if (state_ != FlightState::Takeoff) {
        if (hasDirectionalInput && state_ != FlightState::Braking) {
            // Сначала сглаживаем модуль скорости (разгон/торможение), затем
            // независимо доворачиваем вектор к новому направлению камеры.
            const float speedRate = targetSpeed > speed_
                ? config_.accelerationRate : config_.brakingRate;
            speed_ += (targetSpeed - speed_) * smoothRate(speedRate, dt);
            const Vec3 targetVelocity{
                directionX * speed_,
                directionY * speed_,
                directionZ * speed_
            };
            const float turnBlend = smoothRate(config_.turnRate, dt);
            velocity_.x += (targetVelocity.x - velocity_.x) * turnBlend;
            velocity_.y += (targetVelocity.y - velocity_.y) * turnBlend;
            velocity_.z += (targetVelocity.z - velocity_.z) * turnBlend;
        } else {
            // Экспоненциальное затухание v(t+dt)=v(t)*exp(-k*dt):
            // инерция не зависит от FPS и не обрывается при отпускании клавиш.
            const float decay = std::exp(-brakingDragRate_ * dt);
            velocity_.x *= decay;
            velocity_.y *= decay;
            velocity_.z *= decay;
        }
    }

    speed_ = length(velocity_.x, velocity_.y, velocity_.z);

    const float yawDelta = std::remainder(camera.z - yawPrevious_, 360.0f);
    yawRate_ = dt > 0.0001f ? yawDelta / dt : 0.0f;
    yawPrevious_ = camera.z;

    const bool highSpeed = state_ == FlightState::Boost ||
                           state_ == FlightState::Superboost;
    const float wantedPitch = highSpeed ? clampf(camPitchDegrees, -80.0f, 80.0f) :
        (state_ == FlightState::Hover || state_ == FlightState::Takeoff)
            ? -forwardInput * 14.0f : 0.0f;
    const float maxRoll = highSpeed ? 45.0f : 22.0f;
    const float wantedRoll = clampf(
        -yawRate_ * 0.035f + lateralInput * (highSpeed ? 28.0f : 12.0f),
        -maxRoll, maxRoll);

    bodyPitch_ += (wantedPitch - bodyPitch_) * smoothRate(5.0f, dt);
    bodyRoll_ += (wantedRoll - bodyRoll_) * smoothRate(4.0f, dt);

    const float horizontalSpeed = length(velocity_.x, velocity_.y, 0.0f);
    const float wantedYaw = horizontalSpeed > 0.1f
        ? std::atan2(-velocity_.x, velocity_.y) * kDeg : camera.z;
    bodyYaw_ += std::remainder(wantedYaw - bodyYaw_, 360.0f) *
        smoothRate(config_.turnRate, dt);

    ENTITY::SET_ENTITY_HEADING(ped, bodyYaw_);
    ENTITY::SET_ENTITY_ROTATION(ped, bodyPitch_, bodyRoll_, bodyYaw_, 2, TRUE);

    if (state_ == FlightState::Superboost) {
        updateSuperboostSweep(ped, velocity_, dt);
        if (state_ == FlightState::Superboost) {
            // Только 0.1 м/с опорной скорости, чтобы RAGE не сбрасывал позу.
            // Основное перемещение выполняется проверенным шагом SET_ENTITY_COORDS.
            const float horizontal = length(velocity_.x, velocity_.y, velocity_.z);
            if (horizontal > kEpsilon) {
                ENTITY::SET_ENTITY_VELOCITY(ped,
                    velocity_.x / horizontal * kSweepSupportSpeed,
                    velocity_.y / horizontal * kSweepSupportSpeed,
                    velocity_.z / horizontal * kSweepSupportSpeed);
            } else {
                ENTITY::SET_ENTITY_VELOCITY(ped, 0.0f, 0.0f, 0.0f);
            }
        } else {
            ENTITY::SET_ENTITY_VELOCITY(ped, velocity_.x, velocity_.y, velocity_.z);
        }
    } else {
        clearSweeps();
        if (state_ == FlightState::Hover && !hasDirectionalInput) {
            hoverBobTime_ += dt;
            const float bobVelocity = std::cos(hoverBobTime_ * 2.2f) * 0.045f * 2.2f;
            ENTITY::SET_ENTITY_VELOCITY(ped, velocity_.x, velocity_.y, velocity_.z + bobVelocity);
        } else {
            hoverBobTime_ = 0.0f;
            ENTITY::SET_ENTITY_VELOCITY(ped, velocity_.x, velocity_.y, velocity_.z);
        }
    }

    if ((state_ == FlightState::Boost || state_ == FlightState::Superboost) &&
        ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped) <= 1.25f &&
        (speed_ > kEpsilon ? velocity_.z / speed_ : 0.0f) <= 0.05f &&\n        velocity_.z <= 0.05f && speed_ >= 8.0f) {
        state_ = FlightState::Landing;
        active_ = false;
        landingPending_ = true;
        velocity_ = {};
        ENTITY::SET_ENTITY_HAS_GRAVITY(ped, TRUE);
        ENTITY::SET_ENTITY_VELOCITY(ped, 0.0f, 0.0f, 0.0f);
        PED::SET_PED_CAN_RAGDOLL(ped, TRUE);
        bodyPitch_ = 0.0f;
        bodyRoll_ = 0.0f;
        ENTITY::SET_ENTITY_ROTATION(ped, 0.0f, 0.0f, bodyYaw_, 2, TRUE);
    }

    if (state_ == FlightState::Braking && speed_ < 0.6f) {
        speed_ = 0.0f;
        velocity_ = {};
        superboostReleaseBraking_ = false;
        state_ = FlightState::Hover;
    }
}

void FlightController::shutdown() noexcept {
    const Ped player = PLAYER::PLAYER_PED_ID();
    if (active_) disable(player);
    active_ = false;
    state_ = FlightState::Grounded;
}
} // namespace superman
