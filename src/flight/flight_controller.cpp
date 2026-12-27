#include "flight/flight_controller.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include "enums.h"
#include "natives.h"

namespace superman {
namespace {
using flight_detail::Vec3;
using State = FlightState;
constexpr float kRad = 0.01745329251994329577f;
constexpr float kEpsilon = 0.0001f;
constexpr float kLandingHeight = 1.25f, kImpactSpeed = 8.0f;
constexpr float kIdleDescent = 40.0f; // Только когда парим без движения.
constexpr float kSupportSpeed = 0.1f;
constexpr float kLevels[] = {0.20f, 0.90f, 1.60f};
constexpr float kRootHeight = 0.90f; // Приближённое расстояние от корня стандартного педа до стоп.
constexpr float kMaxStep = 24.0f;
constexpr float kMaxWait = 0.25f;

float response(float rate, float dt) {
    // Точное решение dx/dt = rate*(цель-x) при постоянной цели на интервале dt.
    return 1.0f - std::exp(-rate * dt);
}
float wrap(float angle) { return std::remainder(angle, 360.0f); }
// В обработчике окна нельзя вызывать нативы. Храним только удержание
// направлений. У экранной клавиатуры сообщения и AsyncKeyState могут расходиться.
std::atomic<unsigned> held{0};
// Бит 0 — удержание R, бит 1 — нажатие между двумя тиками.
std::atomic<unsigned> rState{0};
std::atomic<bool> powerHeld{false}, spaceHeld{false};
unsigned directionBit(int code) {
    switch (code) {
        case 'W': return 1u;
        case 'S': return 2u;
        case 'A': return 4u;
        case 'D': return 8u;
        case VK_UP: return 16u;
        case VK_DOWN: return 32u;
        default: return 0u;
    }
}
bool key(int code) { return (GetAsyncKeyState(code) & 0x8000) != 0; }
// Экранный стик и геймпад могут менять оси GTA без события Win32.
// Берём одну копию действия даже при одновременной эмуляции WASD.
bool pressed(int action) {
    return CONTROLS::IS_CONTROL_PRESSED(0, action) ||
           CONTROLS::IS_DISABLED_CONTROL_PRESSED(0, action);
}
float movementAxis(int positive, int negative, int axis, int plus, int minus, bool defaults) {
    const unsigned buttons = held.load();
    const auto down = [buttons](int code) { return key(code) || (buttons & directionBit(code)) != 0; };
    const bool vertical = axis == ControlMoveUpDown;
    const bool p = down(positive), n = down(negative);
    if (p || n || !defaults) return float(p) - float(n);
    auto clean = [](float v) { return std::isfinite(v) ? std::clamp(v, -1.f, 1.f) : 0.f; };
    const float live = clean(CONTROLS::GET_CONTROL_NORMAL(0, axis));
    const float raw = clean(CONTROLS::GET_DISABLED_CONTROL_NORMAL(0, axis));
    const float value = std::abs(live) > std::abs(raw) ? live : raw;
    // Вверх по оси 31 соответствует отрицательному значению.
    if (std::abs(value) > .12f) return axis == ControlMoveUpDown ? -value : value;
    // Дрейф в мёртвой зоне не должен заглушать отдельную кнопку вперёд.
    // Некоторые раскладки выдают только направленные действия 266–269.
    return float(pressed(plus) || pressed(vertical ? ControlMoveUp : ControlMoveRight)) -
           float(pressed(minus) || pressed(vertical ? ControlMoveDown : ControlMoveLeft));
}
bool exists(Ped ped) { return ped != 0 && ENTITY::DOES_ENTITY_EXIST(ped); }
bool fast(State s) { return s == State::Boost || s == State::Superboost; }
bool impact(float height, float speed, float directionZ) {
    return height >= 0.0f && height <= kLandingHeight && speed >= kImpactSpeed && directionZ <= 0.05f;
}
Vec3 vec(Vector3 p) { return {p.x, p.y, p.z}; }
bool finite(Vec3 p) { return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z); }
Vec3 position(Ped ped) { return vec(ENTITY::GET_ENTITY_COORDS(ped, TRUE)); }
// В кадре перед погружением RAGE уже может считать поверхность землёй.
// Проверяем уровень только при близком контакте, не задевая высокие мосты.
bool atWater(Ped ped) {
    if (ENTITY::IS_ENTITY_IN_WATER(ped)) return true;
    const auto p = position(ped);
    float z = 0.f;
    return finite(p) && WATER::GET_WATER_HEIGHT(p.x, p.y, p.z, &z) &&
           std::isfinite(z) && std::abs(p.z - z) <= kLandingHeight;
}
void velocity(Ped ped, Vec3 v) { ENTITY::SET_ENTITY_VELOCITY(ped, v.x, v.y, v.z); }

void maintainClearance(Ped ped, Vec3& motion) {
    const float h = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped);
    if (h >= 0.f && h < 1.65f && ENTITY::HAS_COLLISION_LOADED_AROUND_ENTITY(ped))
        motion.z = std::max(motion.z, std::clamp((1.45f-h)*6.f,-1.f,2.5f));
}

int poll(int handle, BOOL& hit, Vector3& point, Vector3& normal) {
    // BOOL занимает 4 байта. Указатель на C++ bool здесь повредил бы стек.
    Entity entity = 0;
    return invoke<int>(0x3D87450E15D98694ULL, handle, &hit, &point, &normal, &entity);
}
} // namespace

float flight_detail::Vec3::length() const { return std::sqrt(dot(*this)); }

bool FlightController::powerDown() {
    return powerHeld.load() || key(VK_F1 + 9);
}

bool FlightController::sampleR() {
    return rState.fetch_and(1u) != 0;
}

void FlightController::keyboard(DWORD code, WORD, BYTE, BOOL, BOOL, BOOL, BOOL up) {
    if (code == 'R') {
        if (up) rState.fetch_and(2u);
        else rState.store(3u);
        return;
    }
    if (code == VK_F1 + 9) { powerHeld.store(!up); return; }
    if (code == VK_SPACE) { spaceHeld.store(!up); return; }
    if (code > 255) return;
    const unsigned bit = directionBit(static_cast<int>(code));
    if (!bit) return;
    if (up) held.fetch_and(~bit);
    else held.fetch_or(bit);
}

void FlightController::initialize(const FlightConfig& config) {
    held.store(0);
    config_ = config;
    suspended_ = false;
    firstTapPed_ = 0;
    lastToggle_ = key(config_.toggleKey) || (config_.toggleKey == VK_SPACE &&
        (spaceHeld.load() || pressed(ControlJump)));
    lastBoost_ = key(config_.boostKey);
}

FlightController::Input FlightController::sample() {
    Input input;
    const bool toggle = key(config_.toggleKey) || (config_.toggleKey == VK_SPACE &&
        (spaceHeld.load() || pressed(ControlJump)));
    const bool flying = owner_ || toggle;
    input.boost = key(config_.boostKey) ||
        (flying && config_.boostKey == VK_SHIFT && pressed(ControlSprint));
    input.toggleEdge = toggle && !lastToggle_;
    input.boostEdge = input.boost && !lastBoost_;
    lastToggle_ = toggle;
    lastBoost_ = input.boost;
    if (!flying) return input;
    input.forward = movementAxis(config_.forwardKey, config_.backwardKey, ControlMoveUpDown,
        ControlMoveUpOnly, ControlMoveDownOnly, config_.forwardKey == 'W' && config_.backwardKey == 'S');
    input.side = movementAxis(config_.rightKey, config_.leftKey, ControlMoveLeftRight,
        ControlMoveRightOnly, ControlMoveLeftOnly, config_.rightKey == 'D' && config_.leftKey == 'A');
    return input;
}

void FlightController::enable(Ped ped, float cameraYaw, bool groundJump) {
    owner_ = ped;
    inhibitBoost_ = trackingMotion_ = false;
    recovery_ = false;
    stalled_ = blockTime_ = 0.f;
    hadContact_ = false;
    model_ = ENTITY::GET_ENTITY_MODEL(ped);
    ragdoll_ = PED::CAN_PED_RAGDOLL(ped);
    // Первое нажатие могло запустить прыжок GTA. Сохраняем исходный
    // взлёт с земли, но не подбрасываем игрока после схода с обрыва.
    const bool airborne = ENTITY::IS_ENTITY_IN_AIR(ped) != FALSE;
    const float h = groundJump && airborne ? ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped) : -1.f;
    state_ = !wet_ && (!airborne || (h >= 0.f && h <= 2.5f &&
        ENTITY::HAS_COLLISION_LOADED_AROUND_ENTITY(ped) &&
        !ENTITY::IS_ENTITY_WAITING_FOR_WORLD_COLLISION(ped))) ? State::Takeoff : State::Hover;
    previousYaw_ = cameraYaw;
    turnLean_ = slideTime_ = transitionPitch_ = 0.f;
    pose_ = state_;
    yaw_ = ENTITY::GET_ENTITY_ROTATION(ped, 2).z;
    pitch_ = roll_ = bob_ = timer_ = 0.0f;
    primed_ = blocked_ = releaseBrake_ = sweptBrake_ = floorApproach_ = false;
    manualDescent_ = superDescent_ = false;
    currentVelocity_ = {};
    if (state_ == State::Takeoff) currentVelocity_.z = config_.takeoffImpulse;
    currentSpeed_ = currentVelocity_.length();
}

void FlightController::disable(State next) noexcept {
    cancelSweep();
    // В момент смены персонажа PLAYER_PED_ID уже может ссылаться на другого педа.
    // Восстанавливаем только того, чью физику мы действительно меняли.
    if (exists(owner_) && ENTITY::GET_ENTITY_MODEL(owner_) == model_) {
        ENTITY::SET_ENTITY_HAS_GRAVITY(owner_, TRUE);
        PED::SET_PED_CAN_RAGDOLL(owner_, ragdoll_);
        if (!PED::IS_PED_IN_ANY_VEHICLE(owner_, FALSE)) {
            ENTITY::SET_ENTITY_ROTATION(owner_, 0.0f, 0.0f, yaw_, 2, TRUE);
            velocity(owner_, {});
        }
    }
    held.store(0);
    firstTapPed_ = 0;
    owner_ = 0;
    state_ = next;
    currentVelocity_ = targetVelocity_ = {};
    pitch_ = roll_ = currentSpeed_ = 0.0f;
    primed_ = releaseBrake_ = sweptBrake_ = floorApproach_ = blocked_ = false;
    manualDescent_ = superDescent_ = false;
}

void FlightController::shutdown() noexcept {
    if (owner_) disable();
    state_ = State::Grounded;
    drainRetired();
}

void FlightController::stopAtObstacle(const char* reason) {
    slideTime_ = 0.f;
    stopReason_ = reason;
    cancelSweep();
    currentVelocity_ = targetVelocity_ = {};
    currentSpeed_ = 0.0f;
    velocity(owner_, {});
    primed_ = releaseBrake_ = sweptBrake_ = floorApproach_ = false;
    manualDescent_ = superDescent_ = false;
    // Без блокировки удерживаемые W+Shift немедленно вернули бы Boost в стену.
    blocked_ = true;
    trackingMotion_ = false;
    recovery_ = false;
    stalled_ = blockTime_ = 0.f;
    state_ = State::Hover;
}

void FlightController::descendToLand(float dt) {
    if (!manualDescent_) {
        // Перехватываем полёт до обработки отпускания W/Shift. Запоздалый
        // ответ капсулы Superboost больше не должен сдвинуть педа вперёд.
        cancelSweep();
        primed_ = blocked_ = releaseBrake_ = sweptBrake_ = floorApproach_ = false;
        superDescent_ = state_ == State::Superboost;
        manualDescent_ = true;
        slideTime_ = 0.f;
        descentSpeed_ = currentSpeed_ > .35f ? currentSpeed_ : kIdleDescent;
        trackingMotion_ = inhibitBoost_ = false;
        recovery_ = false;
        stalled_ = 0.f;
        state_ = State::Braking; // Вертикальная поза, гравитация пока выключена.
        targetVelocity_ = {};
    }
    const float height = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(owner_);
    if (!std::isfinite(height) || height < 0.0f ||
        ENTITY::IS_ENTITY_WAITING_FOR_WORLD_COLLISION(owner_) ||
        !ENTITY::HAS_COLLISION_LOADED_AROUND_ENTITY(owner_)) {
        // Если высота недостоверна, зависаем без ударной волны.
        stopAtObstacle();
        return;
    }
    if (height <= kLandingHeight) {
        if (atWater(owner_)) stopAtObstacle();
        else disable(State::Landing);
        return;
    }
    // Сохраняем модуль скорости на момент команды. На сверхскорости
    // проверяем вертикальный путь теми же капсулами, что и при полёте.
    currentSpeed_ = descentSpeed_;
    currentVelocity_ = {0.f,0.f,-descentSpeed_};
    if (descentSpeed_ > 100.f && (sweep_.pending || height > 4.f)) {
        stepSweep(dt);
        return;
    }
    // Последний физический шаг не должен пройти сквозь землю.
    currentVelocity_.z = -std::min(descentSpeed_, (height-1.f)/std::max(dt,.001f));
    velocity(owner_, currentVelocity_);
}

void FlightController::selectState(const Input& input, FlightFrame& frame) {
    if (blocked_) {
        // Даже при зажатом спринте возвращаем обычную тягу после паузы.
        // До отпускания комбинации не даём снова разогнаться в препятствие.
        if (input.forward > 0.f && input.boost) {
            blockTime_ += frame.dt;
            if (blockTime_ < .4f || !ENTITY::HAS_COLLISION_LOADED_AROUND_ENTITY(owner_) ||
                ENTITY::IS_ENTITY_WAITING_FOR_WORLD_COLLISION(owner_)) return;
            inhibitBoost_ = true;
        }
        blocked_ = false;
    }
    if (!input.boost || input.forward <= 0.f) inhibitBoost_ = false;
    const bool boost = input.forward > 0.0f && input.boost && !inhibitBoost_;
    if (state_ == State::Superboost) {
        if (boost) return;
        // Отмена шага до опроса: отпускание клавиши не допускает последнего телепорта.
        cancelSweep();
        releaseBrake_ = true;
        sweptBrake_ = true;
        drag_ = config_.boostDragRate;
        state_ = State::Braking;
    }
    if (releaseBrake_) {
        // После снижения до скорости Boost снова разрешаем управление.
        // При удержании W продолжаем движение уже на скорости парения.
        const bool cruise = input.forward > 0 && !input.boost && currentSpeed_ <= config_.hoverSpeed;
        if (currentSpeed_ > config_.boostSpeed ||
            (!cruise && !input.boostEdge && input.side == 0 && input.forward >= 0)) return;
        releaseBrake_ = false;
        sweptBrake_ = false;
        cancelSweep();
    }

    // Вычитание DWORD корректно переживает переполнение таймера игры.
    const DWORD now = GAMEPLAY::GET_GAME_TIMER();
    if (input.forward <= 0.0f || now - tapTime_ > config_.doubleTapWindowMs) primed_ = false;
    if (boost) {
        // Между фронтами Shift есть кадр с отпущенной клавишей. Сохраняем первый
        // фронт при удержании W. На втором сначала восстанавливаем Boost.
        state_ = State::Boost;
        if (input.boostEdge && config_.superboostDoubleTap) {
            if (primed_) {
                state_ = State::Superboost;
                frame.sonicBoom = true;
                primed_ = false;
            } else {
                primed_ = true;
                tapTime_ = now;
            }
        }
    } else if (input.moving()) {
        state_ = State::Hover;
    } else if (state_ != State::Braking && currentSpeed_ > 0.05f) {
        drag_ = fast(state_) ? config_.boostDragRate : config_.hoverDragRate;
        state_ = State::Braking;
    } else if (state_ != State::Braking) {
        state_ = State::Hover;
    }
}

// Проецируем скорость на плоскость фасада. При лобовом контакте
// у касательной нет направления, поэтому выбираем подъём вдоль стены.
void FlightController::slide() {
    const float inward = currentVelocity_.dot(wallNormal_);
    if (inward > .1f*currentSpeed_) { slideTime_ = 0.f; return; }
    Vec3 tangent = currentVelocity_ - wallNormal_*inward;
    if (tangent.length() < currentSpeed_*.18f)
        tangent = Vec3{0.f,0.f,1.f} - wallNormal_*wallNormal_.z;
    const Vec3 out = tangent*(1.f/std::max(kEpsilon,tangent.length())) + wallNormal_*.08f;
    currentVelocity_ = out*(currentSpeed_/std::max(kEpsilon,out.length()));
}

void FlightController::steer(const Input& input, const Vector3& camera, float dt) {
    if (state_ == State::Takeoff || blocked_ || floorApproach_) return;
    if (state_ == State::Braking) {
        // Эквивалент покадрового сопротивления: (exp(-k/60))^(60*dt).
        // Вектор уменьшается целиком, поэтому инерция сохраняет последнее направление.
        currentVelocity_ = currentVelocity_ * std::exp(-drag_ * dt);
        if (currentVelocity_.length() < 0.35f) {
            currentVelocity_ = {};
            releaseBrake_ = false;
            state_ = State::Hover;
        }
    } else if (input.moving()) {
        // В GTA нулевой yaw смотрит вдоль +Y, положительный pitch поднимает взгляд.
        // Вблизи полюсов оставляем ненулевую горизонтальную проекцию курса.
        const float safePitch = std::clamp(camera.x * kRad, -1.553343f, 1.553343f);
        const float yaw = camera.z * kRad;
        const float s = std::sin(yaw), c = std::cos(yaw), cp = std::cos(safePitch);
        const Vec3 forward{-s * cp, c * cp, std::sin(safePitch)};
        const Vec3 right{c, s, 0.0f};
        Vec3 direction = forward * input.forward + right * input.side;
        direction = direction * (1.0f / std::max(direction.length(), kEpsilon));

        const float targetSpeed = state_ == State::Superboost ? config_.superboostSpeed :
                                  state_ == State::Boost ? config_.boostSpeed : config_.hoverSpeed;
        // Неполное отклонение стика даёт малый ход. Диагональ ограничена единицей.
        targetVelocity_ = direction * (targetSpeed * std::min(1.f, std::hypot(input.forward, input.side)));
        // Сразу переносим большую часть поворота камеры на горизонтальную
        // скорость. Матрица вращения сохраняет модуль скорости и вертикальный
        // импульс. Остаток угла отрабатывает штатная инерция TurnRate.
        const float arc = wrap(camera.z - previousYaw_) * kRad * (fast(state_) ? .85f : .70f);
        const float ca = std::cos(arc), sa = std::sin(arc);
        currentVelocity_ = {ca * currentVelocity_.x - sa * currentVelocity_.y,
                            sa * currentVelocity_.x + ca * currentVelocity_.y, currentVelocity_.z};
        // Разделяем ошибку скорости на продольную и поперечную. Поперечная
        // затухает с TurnRate, продольная с AccelerationRate или BrakingRate.
        // На развороте на 180° вектор проходит через ноль без деления на его длину.
        const Vec3 error = targetVelocity_ - currentVelocity_;
        const float turn = response(config_.turnRate, dt);
        const float thrust = response(targetSpeed > currentSpeed_ ?
            config_.accelerationRate : config_.brakingRate, dt);
        currentVelocity_ = currentVelocity_ + error * turn +
            direction * (error.dot(direction) * (thrust - turn));
        const float limit = std::max(targetSpeed, currentSpeed_);
        const float speed = currentVelocity_.length();
        if (speed > limit) currentVelocity_ = currentVelocity_ * (limit / speed);
    } else {
        currentVelocity_ = {};
    }
    currentSpeed_ = currentVelocity_.length();
    if (state_ != State::Superboost) slideTime_ = 0.f;
    if (slideTime_ > 0.f) {
        slideTime_ = std::max(0.f, slideTime_-dt);
        if (targetVelocity_.dot(wallNormal_) > 0.f) slideTime_ = 0.f;
        else slide();
    }
    if (sweptBrake_ && currentSpeed_ < kImpactSpeed) {
        cancelSweep();
        sweptBrake_ = false;
    }
}

void FlightController::orient(const Input& input, const Vector3& camera, float dt, bool aiming) {
    // Разность углов берём по кратчайшей дуге: 179 -> -179 даёт +2°, а не -358°.
    const float yawVelocity = dt > kEpsilon ? wrap(camera.z - previousYaw_) / dt : 0.0f;
    previousYaw_ = camera.z;
    // Курс тела совпадает с камерой даже на разгоне, при боковом скольжении
    // и торможении. Инерция изменяет траекторию, но не направление взгляда.
    yaw_ = wrap(camera.z);
    const bool high = fast(state_);
    const bool neutral = blocked_ || manualDescent_ || floorApproach_ || state_ == State::Braking;
    const float scale = 1.f / std::max(1.f, std::hypot(input.side, input.forward));
    const float speed = std::clamp(currentSpeed_ / std::max(config_.hoverSpeed, .1f), 0.f, 1.f);
    // В начале манёвра переносим вес, с набором скорости усиливаем наклон.
    // Высокоскоростной клип уже горизонтальный. Поверх него нужен только угол камеры.
    const float lean = (.65f + .35f * speed) * scale;
    // Короткое движение корпуса при смене клипа. В середине перехода
    // наклон максимален, на обоих концах его добавка и производная равны нулю.
    if (pose_ != state_) {
        transitionAge_ = 0.f;
        transitionPitch_ = state_ == State::Superboost ? -9.f :
            state_ == State::Boost ? -6.f : fast(pose_) ? 8.f : 0.f;
        pose_ = state_;
    }
    transitionAge_ = std::min(.28f,transitionAge_+dt);
    const float pulse = std::sin(transitionAge_*(3.14159265f/.28f));
    const float viewPitch = std::clamp(camera.x,-80.f,80.f);
    const float weight = neutral ? 0.f : input.forward*(input.forward < 0.f ? 18.f : 16.f)*lean;
    const float basePitch = high ? viewPitch : viewPitch*.65f-weight*(1.f-std::abs(viewPitch)/80.f);
    const float pitchGoal = blocked_ || manualDescent_ || floorApproach_ ? 0.f :
        std::clamp(basePitch+transitionPitch_*pulse*pulse,-80.f,80.f);
    // Анимация виража поверх текущего клипа. Отсекаем мелкое дрожание
    // обзора. Заходим в крен быстрее, чем расправляемся после поворота.
    // Рост yaw означает левый поворот, положительный roll наклоняет вправо.
    // У вертикали азимут почти не меняет направление взгляда.
    const float horizontal = std::cos(std::clamp(camera.x, -90.f, 90.f) * kRad);
    const float strength = std::clamp((std::abs(yawVelocity)*horizontal - 4.f) / 136.f, 0.f, 1.f);
    const float targetLean = neutral ? 0.f : -std::copysign(strength, yawVelocity);
    turnLean_ += (targetLean - turnLean_) * response(strength > 0.f ? 19.f : 10.f, dt);
    const float turnBank = turnLean_ * (high ? 45.f : 20.f) * (aiming ? .75f : 1.f);
    // В крутом вираже боковой ввод не должен переворачивать крен наружу.
    const float strafe = input.side * (high ? 28.f : 22.f * lean);
    const float bank = turnBank + strafe * (1.f - std::abs(turnLean_));
    const float rollLimit = high ? 45.f : 24.f;
    const float rollGoal = neutral ? 0.f : std::clamp(bank, -rollLimit, rollLimit);
    // Экспоненциальное сглаживание оставляет одинаковый отклик при разном FPS.
    const float blend = response(neutral ? 5.5f : 8.f, dt);
    pitch_ += (pitchGoal - pitch_) * blend;
    roll_ += (rollGoal - roll_) * (high && !neutral ? response(15.f, dt) : blend);
    ENTITY::SET_ENTITY_ROTATION(owner_, pitch_, roll_, yaw_, 2, TRUE);
}

void FlightController::cancelSweep() noexcept {
    for (const auto& probe : sweep_.probes) {
        if (probe.handle <= 0) continue;
        for (auto& h : retired_) {
            if (!h) { h = probe.handle; break; }
        }
    }
    sweep_ = {};
}

void FlightController::drainRetired() {
    for (auto& h : retired_) {
        if (!h) continue;
        BOOL hit = FALSE;
        Vector3 p{}, n{};
        if (poll(h, hit, p, n) != 1) h = 0;
    }
}

void FlightController::beginSweep(float dt) {
    if (currentSpeed_ < kEpsilon || dt <= 0.0f) { velocity(owner_, {}); return; }
    if (std::count(retired_.begin(), retired_.end(), 0) < 3) {
        stopAtObstacle();
        return;
    }
    sweep_.start = position(owner_);
    // При восстановлении тяги зазор до земли нужен и для проверяемого
    // шага. Иначе при взгляде вниз капсула снова упиралась в асфальт.
    const bool hover = recovery_ && state_ == State::Hover && !wet_;
    Vec3 motion = currentVelocity_;
    if (hover) maintainClearance(owner_, motion);
    sweep_.speed = motion.length();
    sweep_.direction = motion * (1.0f / sweep_.speed);
    sweep_.distance = std::min(kMaxStep, sweep_.speed * dt);
    if (manualDescent_) {
        const float h = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(owner_);
        if (!std::isfinite(h) || h < 0.f) { stopAtObstacle(); return; }
        sweep_.distance = std::min(sweep_.distance,std::max(0.f,h-1.f));
    }
    sweep_.pending = true;
    const Vec3 end = sweep_.start + sweep_.direction * sweep_.distance;
    STREAMING::REQUEST_COLLISION_AT_COORD(end.x, end.y, end.z);
    // Проходим через поверхность воды, но сохраняем проверку дна, стен и лодок.
    constexpr int solidMask = 511 & ~128; // исключаем IntersectRiver
    for (std::size_t i = 0; i < sweep_.probes.size(); ++i) {
        // В медленном Hover три перекрывающиеся сферы охватывают корпус.
        // Низ на 0,75 м ниже корня оставляет 15 см над уровнем стоп.
        constexpr float hoverOffsets[] = {-.40f, 0.f, .55f};
        const bool compact = hover && currentSpeed_ <= 10.01f;
        const float radius = compact ? .35f : config_.superboostCollisionRadius;
        const float offset = compact ? hoverOffsets[i] : kLevels[i] - kRootHeight;
        sweep_.probes[i].offset = offset;
        const Vec3 a = sweep_.start;
        const int h = invoke<int>(0x28579D1B8F8AAC80ULL,
            a.x, a.y, a.z + offset, end.x, end.y, end.z + offset,
            radius, solidMask, owner_, 7);
        if (h <= 0) { stopAtObstacle("probe-start"); return; }
        sweep_.probes[i].handle = h;
    }
    velocity(owner_, sweep_.direction * kSupportSpeed);
}

void FlightController::stepSweep(float dt) {
    if (ENTITY::IS_ENTITY_WAITING_FOR_WORLD_COLLISION(owner_) ||
        !ENTITY::HAS_COLLISION_LOADED_AROUND_ENTITY(owner_)) {
        stopAtObstacle("streaming");
        return;
    }
    if (!sweep_.pending) { beginSweep(dt); return; }
    sweep_.age += dt;
    // Поза могла немного сместиться от опорной скорости 0.1 м/с. При внешнем
    // телепорте прежняя трасса недействительна, возвращаться к её началу нельзя.
    if (sweep_.age > kMaxWait || (position(owner_) - sweep_.start).length() > 0.25f) {
        stopAtObstacle(sweep_.age > kMaxWait ? "probe-timeout" : "displaced");
        return;
    }
    bool waiting = false;
    for (auto& probe : sweep_.probes) {
        if (!probe.handle) continue; // Готовый handle нельзя опрашивать повторно.
        BOOL hit = FALSE;
        const int status = poll(probe.handle, hit, probe.point, probe.normal);
        if (status == 1) { waiting = true; continue; }
        probe.handle = 0;
        if (status != 2 || (hit && (!finite(vec(probe.point)) || !finite(vec(probe.normal))))) {
            stopAtObstacle("probe-invalid");
            return;
        }
        probe.hit = hit != FALSE;
    }
    if (waiting) {
        velocity(owner_, sweep_.direction * kSupportSpeed);
        return;
    }

    float nearest = 0.0f;
    const Probe* best = nullptr;
    for (std::size_t i = 0; i < sweep_.probes.size(); ++i) {
        const auto& probe = sweep_.probes[i];
        if (!probe.hit) continue;
        Vec3 delta = vec(probe.point) - sweep_.start;
        delta.z -= probe.offset;
        // Скалярная проекция исключает влияние бокового смещения точки касания.
        // Нормаль берём от ТОГО ЖЕ ближайшего удара. Дальний пол не заменяет стену.
        const float along = std::max(0.0f, delta.dot(sweep_.direction));
        if (!best || along < nearest ||
            (along == nearest && probe.normal.z < best->normal.z)) {
            best = &probe;
            nearest = along;
        }
    }
    const float safeDistance = best ?
        std::clamp(nearest - config_.collisionClearance, 0.0f, sweep_.distance) : sweep_.distance;
    const Vec3 destination = sweep_.start + sweep_.direction * safeDistance;
    // keepTasks и keepIK сохраняют активную задачу анимации. Полный шаг
    // не применяется второй раз, даже если попали у самого начала сегмента.
    ENTITY::SET_ENTITY_COORDS_NO_OFFSET(owner_, destination.x, destination.y, destination.z,
                                        TRUE, TRUE, FALSE);
    if (best) {
        const bool floor = !wet_ && best->normal.z > 0.55f && state_ == State::Superboost &&
            sweep_.speed >= kImpactSpeed && sweep_.direction.z <= 0.05f;
        const float height = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(owner_);
        const float gap = destination.z - best->point.z;
        if (manualDescent_) {
            // До пола оставлен безопасный зазор. Последний метр отдаём RAGE.
            const bool surface = best->normal.z > .55f && gap >= 0.f && gap <= config_.collisionClearance+2.5f;
            cancelSweep();
            if (!surface || !std::isfinite(height) || height < 0.f || height > 4.f) stopAtObstacle();
            else if (height <= kLandingHeight && !atWater(owner_)) disable(State::Landing);
            else velocity(owner_,{0.f,0.f,-std::min(descentSpeed_,std::max(0.f,height-1.f)/std::max(dt,.001f))});
        } else if (floor && height >= 0.0f && height <= kLandingHeight && !atWater(owner_)) {
            disable(State::Landing);
        } else if (floor && height > kLandingHeight &&
                   height <= config_.collisionClearance + 2.5f &&
                   gap >= 0.0f && gap <= config_.collisionClearance + 2.5f) {
            // При отвесном пикировании отступ 1.85 м остановит педа выше 1.25 м.
            // Сохраняем подтверждённый удар и доводим последние метры физикой RAGE.
            // На текущем тике скорость нулевая, второй шаг не запускаем.
            cancelSweep();
            floorApproach_ = true;
            floorTime_ = currentSpeed_ = 0.0f;
            currentVelocity_ = {};
            velocity(owner_, {});
        } else if (state_ == State::Superboost && std::abs(best->normal.z) < .55f &&
                   vec(best->normal).length() > .9f) {
            wallNormal_ = vec(best->normal)*(1.f/vec(best->normal).length());
            cancelSweep();
            slideTime_ = .22f;
            slide();
            // До нового проверенного сегмента нет второго перемещения.
            velocity(owner_,{});
        } else {
            stopAtObstacle(best->normal.z > .55f ? "floor-hit" : "obstacle");
        }
        return;
    }
    // Конвейер: готовый сегмент применён, запрос следующего уходит В ЭТОМ же
    // тике. При обычной задержке в один кадр нет потери половины скорости.
    const float elapsed = sweep_.age;
    sweep_ = {};
    if (manualDescent_) {
        const float h = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(owner_);
        if (!std::isfinite(h) || h < 0.f || atWater(owner_)) stopAtObstacle();
        else if (h <= kLandingHeight) disable(State::Landing);
        else if (h <= 4.f) velocity(owner_,{0.f,0.f,-std::min(descentSpeed_,(h-1.f)/std::max(dt,.001f))});
        else beginSweep(elapsed);
        return;
    }
    if (!wet_ && state_ == State::Superboost && impact(ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(owner_),
            currentSpeed_, currentVelocity_.z / std::max(currentSpeed_, kEpsilon)) && !atWater(owner_)) {
        disable(State::Landing);
        return;
    }
    beginSweep(elapsed);
}

void FlightController::monitorMotion(FlightFrame& frame, const Input& input) {
    const float dt = frame.dt;
    // Скорость, переданная RAGE, не доказывает, что персонаж сдвинулся.
    // Сравниваем координаты соседних кадров, исключая покачивание по Z.
    const bool drive = !wet_ && !blocked_ && !floorApproach_ && !sweptBrake_ &&
        (state_ == State::Hover || state_ == State::Boost) && input.moving() &&
        std::hypot(currentVelocity_.x, currentVelocity_.y) > 1.f && dt > 0.f;
    const Vec3 p = drive ? position(owner_) : Vec3{};
    const bool valid = drive && finite(p);
    const Vec3 delta = p - lastPosition_;
    const float distance = std::hypot(delta.x,delta.y);
    frame.measured = valid && trackingMotion_;
    frame.horizontal = frame.measured ? distance/dt : 0.f;
    // Отслеживаем два последовательных интервала без продвижения.
    // Короткое нажатие не должно целиком уходить на ожидание 250 мс.
    if (!valid) {
        if (recovery_) cancelSweep();
        recovery_ = false;
    }
    // Текущее смещение вызвано командой ПРОШЛОГО кадра. Поперечные
    // колебания и откат назад не являются продвижением в заданную сторону.
    frame.progress = frame.measured ? delta.dot(lastDirection_)/dt : 0.f;
    if (valid) {
        const float xy = std::hypot(currentVelocity_.x,currentVelocity_.y);
        lastDirection_ = {currentVelocity_.x/xy,currentVelocity_.y/xy,0.f};
    }
    if (!recovery_ && frame.measured && distance < kMaxStep) {
        stalled_ += dt;
        advance_ += frame.progress*dt;
        ++stationaryFrames_;
    }
    if (!frame.measured || recovery_ || distance >= kMaxStep ||
        (stationaryFrames_ >= 2 && stalled_ >= .05f)) {
        if (frame.measured && !recovery_ && distance < kMaxStep &&
            advance_ < .2f*stalled_ && ENTITY::HAS_COLLISION_LOADED_AROUND_ENTITY(owner_) &&
            !ENTITY::IS_ENTITY_WAITING_FOR_WORLD_COLLISION(owner_))
            recovery_ = true;
        stationaryFrames_ = 0;
        advance_ = stalled_ = 0.f;
    }
    lastPosition_ = p;
    trackingMotion_ = valid;
    frame.motion = blocked_ ? "stop" : wet_ ? "water" : floorApproach_ ? "floor" :
        (state_ == State::Superboost || sweptBrake_ || recovery_) ? "sweep" :
        input.moving() ? "velocity" : "no-input";
    if (config_.debugFlight) {
        char line[96], format[] = "STRING";
        std::snprintf(line, sizeof(line), "F %.2f  Side %.2f  XY %.1f m/s  %s",
            input.forward, input.side, frame.horizontal, frame.motion);
        UI::SET_TEXT_CENTRE(TRUE);
        UI::SET_TEXT_SCALE(0.f,.34f);
        UI::SET_TEXT_OUTLINE();
        UI::_SET_TEXT_ENTRY(format);
        UI::_ADD_TEXT_COMPONENT_STRING(line);
        UI::_DRAW_TEXT(.5f,.12f);
    }
}

void FlightController::move(float dt) {
    // Вода может возвращать нулевую высоту даже вдали от дна. Перемещаемся
    // проверенными отрезками, чтобы сопротивление воды не гасило тягу.
    if (wet_) {
        floorApproach_ = false;
        if (currentSpeed_ > kEpsilon) stepSweep(dt);
        else { cancelSweep(); velocity(owner_, {}); }
        return;
    }
    if (!recovery_ && !sweptBrake_ && state_ != State::Superboost && sweep_.pending) cancelSweep();
    if (floorApproach_) {
        floorTime_ += dt;
        const float h = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(owner_);
        if (h >= 0.0f && h <= kLandingHeight) {
            if (atWater(owner_)) stopAtObstacle();
            else disable(State::Landing);
        }
        else if (floorTime_ > 0.75f || h < 0.0f || h > config_.collisionClearance + 2.5f)
            stopAtObstacle();
        else velocity(owner_, {0.0f, 0.0f, -std::min(7.5f, (h - 1.0f) / std::max(dt, 0.001f))});
        return;
    }
    if (!sweep_.pending && state_ == State::Superboost && impact(ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(owner_),
            currentSpeed_, currentVelocity_.z / std::max(currentSpeed_, kEpsilon)) && !atWater(owner_)) {
        disable(State::Landing);
        return;
    }
    if (state_ == State::Superboost || sweptBrake_ || recovery_) {
        stepSweep(dt);
        return;
    }
    Vec3 applied = currentVelocity_;
    if (state_ == State::Hover && !blocked_ && currentSpeed_ < kEpsilon && dt > kEpsilon) {
        // Скорость из конечной разности высоты. Сумма за полный период равна нулю,
        // покачивание не накапливает вертикальный дрейф и не запускает Braking.
        const float next = bob_ + 2.2f * dt;
        applied.z = 0.045f * (std::sin(next) - std::sin(bob_)) / dt;
        bob_ = std::fmod(next, 6.283185307f);
    } else bob_ = 0.0f;
    // Гасим и остаточную вертикальную скорость при торможении. Оставляем
    // запас до следующего тика даже при провале частоты кадров до 10 Гц.
    if (applied.z < -2.f || (state_ == State::Boost && applied.z < 0.f)) {
        const float h = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(owner_);
        if (!std::isfinite(h) || h < 0 || !ENTITY::HAS_COLLISION_LOADED_AROUND_ENTITY(owner_)) {
            stopAtObstacle();
            return;
        }
        // В Boost скользим над поверхностью и не запускаем ударную посадку.
        const float minimum = state_ == State::Boost ? 0.f : 2.f;
        applied.z = std::max(applied.z, -std::max(minimum,(h-1.f)/.12f));
    }
    if ((state_ == State::Hover || state_ == State::Braking) && !blocked_) {
        // Нормаль последнего удара может оставаться прежней после выхода из
        // контакта. Гасим импульс единожды, дальнейший упор обрабатывает RAGE.
        const bool contact = ENTITY::HAS_ENTITY_COLLIDED_WITH_ANYTHING(owner_) != FALSE;
        if (contact && !hadContact_) {
            const Vec3 n = vec(ENTITY::GET_COLLISION_NORMAL_OF_LAST_HIT_FOR_ENTITY(owner_));
            const float norm2 = n.dot(n);
            if (finite(n) && norm2 > .25f && norm2 < 2.f && applied.dot(n) < 0.f) {
                applied = applied - n * (applied.dot(n)/norm2);
                currentVelocity_ = currentVelocity_ - n * (std::min(0.f,currentVelocity_.dot(n))/norm2);
                currentSpeed_ = currentVelocity_.length();
            }
        }
        hadContact_ = contact;
        // Поддерживаем зазор под стопами, не перехватывая ручную посадку.
        maintainClearance(owner_, applied);
    } else hadContact_ = false;
    applied_ = applied;
    velocity(owner_, applied);
}

float FlightController::readHorizontal() const {
    const auto v = ENTITY::GET_ENTITY_VELOCITY(owner_);
    return std::hypot(v.x,v.y);
}

void FlightController::finishMotion(FlightFrame& frame) {
    // Только обычная тяга. Не повторяем смещения капсулами, посадку или
    // команду остановки. Не усиливаем скорость при частичной потере тяги.
    if (frame.command <= .5f || !owner_ || frame.player != owner_ || !frame.active()) return;
    frame.endSpeed = readHorizontal();
    if (frame.endSpeed < .05f && frame.measured && !hadContact_ &&
        !ENTITY::HAS_ENTITY_COLLIDED_WITH_ANYTHING(owner_) &&
        ENTITY::HAS_COLLISION_LOADED_AROUND_ENTITY(owner_) &&
        !ENTITY::IS_ENTITY_WAITING_FOR_WORLD_COLLISION(owner_)) {
        // Сохраняем ограничение высоты и нормаль, рассчитанные в move().
        velocity(owner_, applied_);
        frame.retried = true;
    }
}

FlightFrame FlightController::update(float dt, bool aiming) {
    FlightFrame frame;
    applied_ = {};
    frame.dt = std::isfinite(dt) ? std::clamp(dt, 0.0f, 0.1f) : 0.0f;
    if (!config_.enabled) return frame;
    drainRetired();
    if (state_ == State::Landing) state_ = State::Grounded;
    Input input = sample();
    frame.forward = input.forward;
    frame.side = input.side;
    if (!owner_ && !input.toggleEdge && !firstTapPed_) return frame;

    const Ped ped = PLAYER::PLAYER_PED_ID();
    DWORD process = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &process);
    const bool interrupted = CUTSCENE::IS_CUTSCENE_ACTIVE() ||
        STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS() || !exists(ped) ||
        ENTITY::IS_ENTITY_DEAD(ped) || PED::IS_PED_IN_ANY_VEHICLE(ped, TRUE);
    if (interrupted || (owner_ && (owner_ != ped || ENTITY::GET_ENTITY_MODEL(ped) != model_))) {
        firstTapPed_ = 0;
        suspended_ = false;
        if (owner_) disable();
        return frame;
    }

    wet_ = ENTITY::IS_ENTITY_IN_WATER(ped) || PED::IS_PED_SWIMMING(ped) ||
           PED::IS_PED_SWIMMING_UNDER_WATER(ped);
    Vector3 camera = CAM::GET_GAMEPLAY_CAM_ROT(2);
    // Потеря фокуса, пауза или один неверный кадр камеры не должны
    // сбрасывать игрока с высоты. Старая капсула больше не применяется.
    const char* pause = process != GetCurrentProcessId() ? "focus" :
        UI::IS_PAUSE_MENU_ACTIVE() ? "pause" :
        !PLAYER::IS_PLAYER_CONTROL_ON(PLAYER::PLAYER_ID()) ? "control" :
        !finite(vec(camera)) ? "camera" : nullptr;
    if (pause) {
        held.store(0);
        firstTapPed_ = 0;
        spaceHeld.store(false);
        frame.motion = pause;
        if (owner_) {
            stopAtObstacle();
            suspended_ = true;
            ENTITY::SET_ENTITY_HAS_GRAVITY(ped, FALSE);
            PED::SET_PED_CAN_RAGDOLL(ped, FALSE);
            frame.player = ped;
            frame.state = state_;
        }
        return frame;
    }
    if (suspended_) {
        input = {};
        suspended_ = false;
    }
    // Одно нажатие остаётся штатным прыжком. Считаем только два фронта
    // с отпусканием между ними. Таймер Shift и таймер полёта независимы.
    bool groundJump = false;
    if (config_.toggleKey == VK_SPACE && (input.toggleEdge || firstTapPed_)) {
        const DWORD now = GAMEPLAY::GET_GAME_TIMER();
        if (firstTapPed_ != ped || now - flightTapTime_ > config_.flightTapMs)
            firstTapPed_ = 0;
        if (input.toggleEdge) {
            input.toggleEdge = firstTapPed_ != 0;
            if (input.toggleEdge) groundJump = firstTapGrounded_;
            else firstTapGrounded_ = !owner_ && !wet_ && !ENTITY::IS_ENTITY_IN_AIR(ped) &&
                PED::IS_PED_ON_FOOT(ped) && !PED::IS_PED_RAGDOLL(ped);
            firstTapPed_ = input.toggleEdge ? 0 : ped;
            flightTapTime_ = now;
        }
        if (!owner_ && !input.toggleEdge) return frame;
    }
    const bool started = !owner_;
    bool requestDescent = false, cancelDescent = false;
    if (!started && input.toggleEdge) {
        if (wet_ || !config_.safeToggleLanding) { disable(); return frame; }
        if (manualDescent_) cancelDescent = true;
        else if (state_ != State::Boost) {
            const float height = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped);
            if (height >= 0 && height <= kLandingHeight && ENTITY::HAS_COLLISION_LOADED_AROUND_ENTITY(ped)) {
                disable();
                return frame;
            }
            requestDescent = true;
        }
    }
    if (started) {
        if (!wet_ && !ENTITY::IS_ENTITY_IN_AIR(ped) &&
            (!PED::IS_PED_ON_FOOT(ped) || PED::IS_PED_RAGDOLL(ped))) return frame;
        enable(ped, camera.z, groundJump);
        frame.tookOff = state_ == State::Takeoff;
        frame.enteredHover = !wet_ && state_ == State::Hover;
    }
    frame.player = ped;
    frame.motion = frame.enteredHover ? "air-entry" : "takeoff";
    PED::SET_PED_CAN_RAGDOLL(ped, FALSE);
    ENTITY::SET_ENTITY_HAS_GRAVITY(ped, FALSE);
    // Читаем игровое действие приседания с учётом переназначений. Саму
    // задачу приседания блокируем только пока управляем персонажем в полёте.
    CONTROLS::DISABLE_CONTROL_ACTION(0, ControlDuck, TRUE);
    // Клавиши и игровые оси уже прочитаны. Не даём штатной ходьбе
    // параллельно управлять персонажем. Оси обзора оставляем игре.
    for (int action : {ControlMoveLeftRight, ControlMoveUpDown, ControlMoveUpOnly,
                       ControlMoveDownOnly, ControlMoveLeftOnly, ControlMoveRightOnly,
                       ControlMoveLeft, ControlMoveRight, ControlMoveUp, ControlMoveDown})
        CONTROLS::DISABLE_CONTROL_ACTION(0, action, TRUE);
    const bool superApproach = state_ == State::Superboost || superDescent_;
    if (started) {
        // С земли даём импульс взлёта, при входе с высоты гасим скорость.
        velocity(ped, currentVelocity_);
    } else if (cancelDescent) {
        stopAtObstacle();
    } else if (requestDescent || manualDescent_ || ((wet_ || state_ != State::Boost) && CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, ControlDuck))) {
        frame.motion = "descent";
        frame.landingRequested = true;
        // По команде посадки в воде возвращаем штатное плавание без удара.
        if (wet_) disable();
        else descendToLand(frame.dt);
    } else if (state_ == State::Takeoff) {
        timer_ += frame.dt;
        if (timer_ + 1.0e-6f >= config_.takeoffDuration) {
            state_ = State::Hover;
            currentVelocity_ = {};
            currentSpeed_ = 0.0f;
        }
        velocity(ped, currentVelocity_);
    } else {
        if (floorApproach_ && (!input.boost || input.forward <= 0.0f)) floorApproach_ = false;
        if (!floorApproach_) selectState(input, frame);
        if (!owner_) return frame;
        steer(input, camera, frame.dt);
        monitorMotion(frame, input);
        move(frame.dt);
        if (blocked_) frame.motion = stopReason_;
        else if (sweep_.pending) frame.motion = "sweep";
    }
    if (owner_) {
        orient(input, camera, frame.dt, aiming);
        frame.command = std::hypot(applied_.x,applied_.y);
        if (frame.command > .5f) frame.afterTurn = readHorizontal();
        // Не перезаписываем ввод стика старым курсом. Исправляем только
        // сдвиг камеры, вызванный поворотом самого педа в пределах этого тика.
        if (CAM::IS_GAMEPLAY_CAM_RENDERING() && CAM::IS_FOLLOW_PED_CAM_ACTIVE() &&
            CAM::GET_FOLLOW_PED_CAM_VIEW_MODE() != 4) {
            const float after = CAM::GET_GAMEPLAY_CAM_ROT(2).z;
            if (std::isfinite(after) && std::abs(wrap(after - camera.z)) > .05f)
                CAM::SET_GAMEPLAY_CAM_RELATIVE_HEADING(0.f);
        }
    }
    frame.superLanding = superApproach && state_ == State::Landing;
    frame.landingRequested = frame.landingRequested || manualDescent_ || floorApproach_ || state_ == State::Landing;
    frame.state = state_;
    frame.speed = currentSpeed_;
    if (state_ != State::Superboost) frame.sonicBoom = false;
    return frame;
}

} // namespace superman
