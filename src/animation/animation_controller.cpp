#include "animation/animation_controller.h"

#include <algorithm>
#include <cstring>

#include "natives.h"

namespace superman {
namespace {
constexpr int kLoopFlag = 9;         // AF_LOOPING | AF_NOT_INTERRUPTABLE
constexpr int kFrozenFrameFlag = 10; // AF_HOLD_LAST_FRAME | AF_NOT_INTERRUPTABLE

char kHoverDictionary[] = "gtaxdev@hover_anim";
char kHoverClip[] = "hover_anim";
char kBoostDictionary[] = "gtaxdev@boost_anim";
char kBoostClip[] = "boost_anim";
char kSuperboostDictionary[] = "gtaxdev@superboost_anim";
char kSuperboostClip[] = "superboost_anim";

struct AnimationEntry {
    char* dictionary;
    char* clip;
};

AnimationEntry animationForState(FlightState state) noexcept {
    switch (state) {
    case FlightState::Takeoff:
    case FlightState::Hover:
    case FlightState::Braking:
        return {kHoverDictionary, kHoverClip};
    case FlightState::Boost:
        return {kBoostDictionary, kBoostClip};
    case FlightState::Superboost:
        return {kSuperboostDictionary, kSuperboostClip};
    default:
        return {nullptr, nullptr};
    }
}

bool sameAnimation(const char* a, const char* b) noexcept {
    return a && b && std::strcmp(a, b) == 0;
}

float normalizedFreezePhase(Ped player, char* dictionary, char* clip,
                            float freezeSeconds) {
    // GET_ENTITY_ANIM_TOTAL_TIME возвращает длительность именно указанного
    // клипа в секундах. Переводим абсолютную отметку в нормализованную фазу.
    const float duration = ENTITY::GET_ENTITY_ANIM_TOTAL_TIME(player, dictionary, clip);
    if (duration <= 0.001f) return 0.0f;
    return std::clamp(freezeSeconds / duration, 0.0f, 0.999f);
}

void stopAnimation(Ped player, const char* dictionary, const char* clip) {
    if (!dictionary || !clip) return;
    AI::STOP_ANIM_TASK(player,
        const_cast<char*>(dictionary),
        const_cast<char*>(clip), 0.0f);
}

void playLoop(Ped player, char* dictionary, char* clip) {
    AI::TASK_PLAY_ANIM(player, dictionary, clip,
        8.0f, -8.0f, -1, kLoopFlag, 1.0f,
        FALSE, FALSE, FALSE);
}

void playFrozen(Ped player, char* dictionary, char* clip, float freezeSeconds) {
    const float phase = normalizedFreezePhase(player, dictionary, clip, freezeSeconds);
    AI::TASK_PLAY_ANIM(player, dictionary, clip,
        8.0f, -8.0f, -1, kFrozenFrameFlag, 0.0f,
        FALSE, FALSE, FALSE);
    ENTITY::SET_ENTITY_ANIM_CURRENT_TIME(player, dictionary, clip, phase);
    ENTITY::SET_ENTITY_ANIM_SPEED(player, dictionary, clip, 0.0f);
}
} // namespace

void AnimationController::initialize(float superboostFreezeSeconds) noexcept {
    superboostFreezeSeconds_ = std::max(0.0f, superboostFreezeSeconds);
}

void AnimationController::update(Ped player, FlightState state, bool flying) {
    if (!flying || player == 0 || !ENTITY::DOES_ENTITY_EXIST(player)) {
        if (flying == false && player != 0 && ENTITY::DOES_ENTITY_EXIST(player) &&
            hasCurrentAnimation_) {
            stopAnimation(player, currentDictionary_, currentClip_);
        }
        shutdown();
        return;
    }

    const AnimationEntry desired = animationForState(state);
    if (!desired.dictionary || !desired.clip) return;

    char* targetDictionary = desired.dictionary;
    char* targetClip = desired.clip;
    bool targetIsDedicatedSuperboost = false;

    // Не останавливаем текущую позу, пока новая анимация не загружена.
    // Это исключает T-pose во время потоковой загрузки .ycd.
    if (state == FlightState::Superboost) {
        STREAMING::REQUEST_ANIM_DICT(kSuperboostDictionary);
        if (STREAMING::HAS_ANIM_DICT_LOADED(kSuperboostDictionary)) {
            targetDictionary = kSuperboostDictionary;
            targetClip = kSuperboostClip;
            targetIsDedicatedSuperboost = true;
        } else {
            STREAMING::REQUEST_ANIM_DICT(kBoostDictionary);
            if (!STREAMING::HAS_ANIM_DICT_LOADED(kBoostDictionary)) {
                return; // Оставляем последнюю рабочую анимацию.
            }
            targetDictionary = kBoostDictionary;
            targetClip = kBoostClip;
        }
    } else {
        STREAMING::REQUEST_ANIM_DICT(targetDictionary);
        if (!STREAMING::HAS_ANIM_DICT_LOADED(targetDictionary)) {
            return; // Не сбрасываем старую позу на время загрузки словаря.
        }
    }

    const bool animationChanged =
        !hasCurrentAnimation_ ||
        currentState_ != state ||
        !sameAnimation(currentDictionary_, targetDictionary) ||
        !sameAnimation(currentClip_, targetClip);

    if (animationChanged) {
        if (hasCurrentAnimation_) {
            stopAnimation(player, currentDictionary_, currentClip_);
        }

        currentDictionary_ = targetDictionary;
        currentClip_ = targetClip;
        currentState_ = state;
        hasCurrentAnimation_ = true;

        if (state == FlightState::Superboost && targetIsDedicatedSuperboost) {
            playFrozen(player, targetDictionary, targetClip, superboostFreezeSeconds_);
        } else {
            // Пока уникальный Superboost YCD загружается, используем Boost loop.
            playLoop(player, targetDictionary, targetClip);
        }
        return;
    }

    if (state == FlightState::Superboost && targetIsDedicatedSuperboost) {
        if (!ENTITY::IS_ENTITY_PLAYING_ANIM(player, targetDictionary, targetClip, 3)) {
            playFrozen(player, targetDictionary, targetClip, superboostFreezeSeconds_);
        } else {
            // Фиксируем одну и ту же абсолютную отметку каждый игровой тик.
            const float phase = normalizedFreezePhase(
                player, targetDictionary, targetClip, superboostFreezeSeconds_);
            ENTITY::SET_ENTITY_ANIM_CURRENT_TIME(player, targetDictionary, targetClip, phase);
            ENTITY::SET_ENTITY_ANIM_SPEED(player, targetDictionary, targetClip, 0.0f);
        }
        return;
    }

    if (!ENTITY::IS_ENTITY_PLAYING_ANIM(player, targetDictionary, targetClip, 3)) {
        playLoop(player, targetDictionary, targetClip);
    }
}

void AnimationController::shutdown() noexcept {
    currentDictionary_ = nullptr;
    currentClip_ = nullptr;
    currentState_ = FlightState::Grounded;
    hasCurrentAnimation_ = false;
}
} // namespace superman
