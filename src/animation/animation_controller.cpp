#include "animation/animation_controller.h"

#include <algorithm>
#include <cmath>
#include "natives.h"

namespace superman {
namespace {
constexpr Hash kParachute = 0xFBAB5776u;
constexpr int kHover = 0, kBoost = 1, kSuper = 2;
struct Clip { const char* dict; const char* name; };
constexpr Clip kClips[] = {
    {"gtaxdev@hover_anim", "hover_anim"},
    {"gtaxdev@boost_anim", "boost_anim"},
    {"gtaxdev@superboost_anim", "superboost_anim"},
    {"amb@medic@standing@kneel@enter", "enter"}
};

bool ready(int index) {
    return STREAMING::HAS_ANIM_DICT_LOADED(const_cast<char*>(kClips[index].dict)) != FALSE;
}
void stop(Ped ped, int index) {
    if (index < 0) return;
    const auto& clip = kClips[index];
    // Останавливаем именно свой клип. Отрицательная скорость смешивания выводит
    // его из стека постепенно, без обрыва остальных задач персонажа.
    AI::STOP_ANIM_TASK(ped, const_cast<char*>(clip.dict), const_cast<char*>(clip.name), -6.0f);
}
} // namespace

void AnimationController::initialize(const FlightConfig& config) noexcept {
    freezeSeconds_ = config.superboostFreezeSeconds;
}

void AnimationController::acquire(Ped ped) {
    owner_ = ped;
    model_ = ENTITY::GET_ENTITY_MODEL(ped);
    // Восстанавливаем рюкзак и парашют только если они были до включения полёта.
    flag362_ = PED::GET_PED_CONFIG_FLAG(ped, 362, TRUE);
    flag363_ = PED::GET_PED_CONFIG_FLAG(ped, 363, TRUE);
    hadChute_ = WEAPON::HAS_PED_GOT_WEAPON(ped, kParachute, FALSE);
    ammo_ = hadChute_ ? WEAPON::GET_AMMO_IN_PED_WEAPON(ped, kParachute) : 0;
    bag_ = PED::GET_PED_DRAWABLE_VARIATION(ped, 5);
    texture_ = PED::GET_PED_TEXTURE_VARIATION(ped, 5);
    palette_ = PED::GET_PED_PALETTE_VARIATION(ped, 5);
    requestDelay_ = 0.0f;
}

void AnimationController::suppressFall(float dt, bool entering) {
    // Значение -1 соответствует отсутствию парашютной задачи, 0 уже означает свободное падение.
    const bool swimming = PED::IS_PED_SWIMMING(owner_) || PED::IS_PED_SWIMMING_UNDER_WATER(owner_);
    const int chute = PED::GET_PED_PARACHUTE_STATE(owner_);
    // Задача свободного падения может перекрывать верх тела даже когда
    // основной клип ещё числится активным, а состояние парашюта равно -1.
    const bool forced = chute >= 0 || PED::IS_PED_IN_PARACHUTE_FREE_FALL(owner_) ||
        PED::IS_PED_RAGDOLL(owner_);
    const bool falling = forced || PED::IS_PED_FALLING(owner_);
    conflictRetry_ = std::max(0.f, conflictRetry_-dt);
    const bool escalation = chute >= 0 && chute != lastChute_;
    const bool lostPose = (falling || swimming) && (current_ < 0 || !ENTITY::IS_ENTITY_PLAYING_ANIM(owner_,
        const_cast<char*>(kClips[current_].dict), const_cast<char*>(kClips[current_].name), 3));
    // Краткий IS_PED_FALLING во время смешивания не повод разрушать живую
    // задачу. Если её действительно вытеснили, восстанавливаем позу в этом тике.
    // Первый пробел запускает штатный прыжок. При втором пробеле его
    // задача ещё может управлять корнем педа даже без IS_PED_FALLING.
    // Снимаем её только на входе в полёт, до запуска первого клипа.
    const bool jumping = entering && PED::IS_PED_JUMPING(owner_);
    const bool takeover = jumping || (forced && (!conflict_ || escalation || conflictRetry_ <= 0)) ||
        (swimming && !swimming_) || (lostPose && conflictRetry_ <= 0);
    if (takeover) {
        conflictRetry_ = .30f;
        // Очистка каждый кадр сбивала бы собственный TASK_PLAY_ANIM. Защищаем
        // физику текущего тика, поскольку CLEAR может обнулить скорость и поворот.
        const Vector3 v = ENTITY::GET_ENTITY_VELOCITY(owner_);
        const Vector3 r = ENTITY::GET_ENTITY_ROTATION(owner_, 2);
        AI::CLEAR_PED_TASKS_IMMEDIATELY(owner_);
        ENTITY::SET_ENTITY_ROTATION(owner_, r.x, r.y, r.z, 2, TRUE);
        ENTITY::SET_ENTITY_VELOCITY(owner_, v.x, v.y, v.z);
        ENTITY::SET_ENTITY_HAS_GRAVITY(owner_, FALSE);
        PED::SET_PED_CAN_RAGDOLL(owner_, FALSE);
        current_ = -1;
    }
    conflict_ = forced;
    swimming_ = swimming;
    lastChute_ = chute;
    // ControlDuck (36) уже заблокирован и обработан в FlightController.
    constexpr int controls[] = {144, 145, 21, 22, 44, 140, 141, 142};
    for (int id : controls) CONTROLS::DISABLE_CONTROL_ACTION(0, id, TRUE);
    WEAPON::REMOVE_WEAPON_FROM_PED(owner_, kParachute);
    if (PED::GET_PED_DRAWABLE_VARIATION(owner_,5) != 0 ||
        PED::GET_PED_TEXTURE_VARIATION(owner_,5) != 0)
        PED::SET_PED_COMPONENT_VARIATION(owner_, 5, 0, 0, 0);
    PED::SET_PED_CONFIG_FLAG(owner_, 362, FALSE);
    PED::SET_PED_CONFIG_FLAG(owner_, 363, FALSE);
    PED::SET_PED_RESET_FLAG(owner_, 217, TRUE);
}

void AnimationController::play(int index) {
    const auto& clip = kClips[index];
    const bool frozen = index == kSuper;
    const bool changed = current_ != index;
    const bool lost = !changed &&
        !ENTITY::IS_ENTITY_PLAYING_ANIM(owner_, const_cast<char*>(clip.dict),
                                      const_cast<char*>(clip.name), 3);
    if (changed || lost) {
        // Новая полнотелая задача сама заменяет старую. STOP до PLAY оставлял
        // окно для штатного падения. Останавливаем клип только при выходе.
        // Как в первой версии, гравитацией управляет FlightController.
        // 9 = LOOPING | NOT_INTERRUPTABLE. 10 = HOLD_LAST_FRAME | NOT_INTERRUPTABLE.
        // Время -1 означает отсутствие тайм-аута. Корневое перемещение задаёт физика.
        // Если задача пропала, не смешиваем её замену с позой падения.
        // Быстрый выход на сверхзвук, более мягкое раскрытие при торможении.
        const float blendIn = (lost || current_ < 0) ? 1000.f :
            frozen ? 9.f : index == kHover ? 4.5f : 6.f;
        AI::TASK_PLAY_ANIM(owner_, const_cast<char*>(clip.dict), const_cast<char*>(clip.name),
            blendIn, -6.0f, -1, frozen ? 10 : 9, frozen ? 0.0f : 1.0f, FALSE, FALSE, FALSE);
        current_ = index;
    }
    if (frozen) {
        // Сразу после старта натив иногда возвращает 0. Пересчёт каждый тик
        // позволяет зафиксировать нужный кадр, когда появится настоящая длительность.
        const float total = ENTITY::GET_ENTITY_ANIM_TOTAL_TIME(owner_,
            const_cast<char*>(clip.dict), const_cast<char*>(clip.name));
        const float phase = std::isfinite(total) && total > 0.0001f ?
            std::clamp(freezeSeconds_ / total, 0.0f, 0.999f) : 0.0f;
        ENTITY::SET_ENTITY_ANIM_CURRENT_TIME(owner_, const_cast<char*>(clip.dict),
                                            const_cast<char*>(clip.name), phase);
        ENTITY::SET_ENTITY_ANIM_SPEED(owner_, const_cast<char*>(clip.dict),
                                     const_cast<char*>(clip.name), 0.0f);
    }
}

void AnimationController::update(const FlightFrame& frame) {
    if (frame.superLanding && frame.state == FlightState::Landing && owner_ &&
        owner_ == frame.player && ENTITY::DOES_ENTITY_EXIST(owner_) &&
        ENTITY::GET_ENTITY_MODEL(owner_) == model_ && !ENTITY::IS_ENTITY_DEAD(owner_) && ready(3)) {
        // Отпускаем замороженную позу, запускаем однократное опускание на колено.
        // shutdown вернёт IK и одежду, не прерывая новый клип.
        stop(owner_,current_);
        current_ = -1;
        AI::TASK_PLAY_ANIM(owner_,const_cast<char*>(kClips[3].dict),const_cast<char*>(kClips[3].name),
                           9.f,-5.f,850,0,1.f,FALSE,FALSE,FALSE);
    }
    if (!frame.active() || !frame.player || !ENTITY::DOES_ENTITY_EXIST(frame.player)) {
        if (owner_) shutdown();
        return;
    }
    if (owner_ && owner_ != frame.player) shutdown();
    if (!owner_) acquire(frame.player);
    // Штатная постановка стоп на асфальт поджимает колени в низком Hover.
    suppressFall(frame.dt, frame.enteredHover || frame.tookOff);
    PED::SET_PED_CAN_LEG_IK(owner_, FALSE);

    // Запрашиваем словари полёта и посадки заранее. Никогда не блокируем игровой поток
    // ожиданием YCD: незарегистрированный DLC не должен подвесить игру.
    requestDelay_ -= frame.dt;
    if (requestDelay_ <= 0.0f) {
        for (const auto& clip : kClips) {
            STREAMING::REQUEST_ANIM_DICT(const_cast<char*>(clip.dict));
        }
        requestDelay_ = 1.0f;
    }
    int desired = frame.state == FlightState::Superboost ? kSuper :
                  frame.state == FlightState::Boost ? kBoost : kHover;
    if (desired == kSuper && !ready(kSuper)) desired = kBoost;
    if (!ready(desired)) {
        if (current_ >= 0 && ready(current_)) desired = current_;
        else if (ready(kHover)) desired = kHover;
        else return;
    }
    // Переходы между Takeoff, Hover и Braking не перезапускают общий клип.
    play(desired);
}

void AnimationController::shutdown() noexcept {
    if (!owner_) return;
    if (ENTITY::DOES_ENTITY_EXIST(owner_) && ENTITY::GET_ENTITY_MODEL(owner_) == model_) {
        stop(owner_, current_);
        PED::SET_PED_CAN_LEG_IK(owner_, TRUE);
        PED::SET_PED_CONFIG_FLAG(owner_, 362, flag362_);
        PED::SET_PED_CONFIG_FLAG(owner_, 363, flag363_);
        PED::SET_PED_RESET_FLAG(owner_, 217, FALSE);
        if (hadChute_ && !ENTITY::IS_ENTITY_DEAD(owner_))
            WEAPON::GIVE_WEAPON_TO_PED(owner_, kParachute, ammo_, FALSE, FALSE);
        PED::SET_PED_COMPONENT_VARIATION(owner_, 5, bag_, texture_, palette_);
    }
    for (const auto& clip : kClips)
        STREAMING::REMOVE_ANIM_DICT(const_cast<char*>(clip.dict));
    owner_ = 0;
    current_ = -1;
    conflict_ = swimming_ = false;
    conflictRetry_ = 0;
    lastChute_ = -1;
}
} // namespace superman
