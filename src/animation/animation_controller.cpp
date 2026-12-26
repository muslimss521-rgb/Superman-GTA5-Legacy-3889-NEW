#include "animation/animation_controller.h"

#include <Windows.h>

#include "natives.h"

namespace superman {
namespace {
constexpr int kLoopFlag = 9;         // AF_LOOPING | AF_NOT_INTERRUPTABLE
constexpr int kFrozenFrameFlag = 10; // AF_HOLD_LAST_FRAME | AF_NOT_INTERRUPTABLE

char kBoostDictionary[] = "gtaxdev@boost_anim";
char kBoostClip[] = "boost_anim";

struct AnimationEntry {
    const char* dictionary;
    const char* clip;
};

AnimationEntry animationForState(FlightState state) noexcept {
    switch (state) {
    case FlightState::Takeoff:
    case FlightState::Hover:
    case FlightState::Braking:
        return {"gtaxdev@hover_anim", "hover_anim"};
    case FlightState::Boost:
        return {kBoostDictionary, kBoostClip};
    case FlightState::Superboost:
        return {"gtaxdev@superboost_anim", "superboost_anim"};
    default:
        return {nullptr, nullptr};
    }
}

float computeNormalizedPhase(Ped player, const char* dictionary, const char* clip, float freezeSeconds) {
    // Получаем длительность активного клипа нативом ScriptHookV.
    const float duration = ENTITY::GET_ENTITY_ANIM_TOTAL_TIME(
        player, const_cast<char*>(dictionary), const_cast<char*>(clip));
    if (duration <= 0.001f) {
        return 0.999f;
    }
    float phase = freezeSeconds / duration;
    if (phase >= 1.0f) phase = 0.999f;
    if (phase < 0.0f) phase = 0.0f;
    return phase;
}

void playLoop(Ped player, const char* dictionary, const char* clip) {
    AI::TASK_PLAY_ANIM(
        player,
        const_cast<char*>(dictionary),
        const_cast<char*>(clip),
        8.0f,
        -8.0f,
        -1,
        kLoopFlag,
        1.0f,
        FALSE,
        FALSE,
        FALSE
    );
}

void playSuperboostFrozenAtOneSecond(Ped player, const char* dictionary, const char* clip, float freezeSeconds) {
    char* dictPtr = const_cast<char*>(dictionary);
    char* clipPtr = const_cast<char*>(clip);
    const float phase = computeNormalizedPhase(player, dictionary, clip, freezeSeconds);

    AI::TASK_PLAY_ANIM(
        player,
        dictPtr,
        clipPtr,
        8.0f,
        -8.0f,
        -1,
        kFrozenFrameFlag,
        0.0f,
        FALSE,
        FALSE,
        FALSE
    );

    ENTITY::SET_ENTITY_ANIM_CURRENT_TIME(player, dictPtr, clipPtr, phase);
    ENTITY::SET_ENTITY_ANIM_SPEED(player, dictPtr, clipPtr, 0.0f);
}
} // namespace

void AnimationController::initialize(float superboostFreezeSeconds) noexcept {
    superboostFreezeSeconds_ = superboostFreezeSeconds < 0.0f ? 0.0f : superboostFreezeSeconds;
}

void AnimationController::update(Ped player, FlightState state, bool flying) {
    if (!flying) {
        if (player != 0 && ENTITY::DOES_ENTITY_EXIST(player)) {
            if (hasCurrentAnimation_ && currentDictionary_ && currentClip_) {
                AI::STOP_ANIM_TASK(
                    player,
                    const_cast<char*>(currentDictionary_),
                    const_cast<char*>(currentClip_),
                    0.0f
                );
            }
        }
        shutdown();
        return;
    }

    if (player == 0 || !ENTITY::DOES_ENTITY_EXIST(player)) {
        shutdown();
        return;
    }

    const AnimationEntry desired = animationForState(state);
    if (!desired.dictionary || !desired.clip) {
        shutdown();
        return;
    }

    const bool stateChanged =
        !hasCurrentAnimation_ ||
        currentState_ != state ||
        (currentDictionary_ != desired.dictionary &&
         !(state == FlightState::Superboost && currentDictionary_ == kBoostDictionary)) ||
        (currentClip_ != desired.clip && currentClip_ != kBoostClip);

    if (stateChanged) {
        if (hasCurrentAnimation_ && currentDictionary_ && currentClip_) {
            AI::STOP_ANIM_TASK(
                player,
                const_cast<char*>(currentDictionary_),
                const_cast<char*>(currentClip_),
                0.0f
            );
        }
        currentState_ = state;
        currentDictionary_ = desired.dictionary;
        currentClip_ = desired.clip;
        hasCurrentAnimation_ = true;
        animationAttemptStartedMs_ = GetTickCount64();
    }

    // Once the dedicated Superboost dictionary finishes streaming, switch from the
    // temporary Boost pose without restarting the state machine every frame.
    if (state == FlightState::Superboost &&
        currentDictionary_ == kBoostDictionary &&
        STREAMING::HAS_ANIM_DICT_LOADED(const_cast<char*>(desired.dictionary))) {
        AI::STOP_ANIM_TASK(player, const_cast<char*>(currentDictionary_), const_cast<char*>(currentClip_), 0.0f);
        currentDictionary_ = desired.dictionary;
        currentClip_ = desired.clip;
    }

    char* dictPtr = const_cast<char*>(currentDictionary_);
    char* clipPtr = const_cast<char*>(currentClip_);

    if (!STREAMING::HAS_ANIM_DICT_LOADED(dictPtr)) {
        STREAMING::REQUEST_ANIM_DICT(dictPtr);
        // Keep the character out of T-pose while the dedicated Superboost YCD streams.
        if (state == FlightState::Superboost) {
            STREAMING::REQUEST_ANIM_DICT(kBoostDictionary);
            if (STREAMING::HAS_ANIM_DICT_LOADED(kBoostDictionary)) {
                currentDictionary_ = kBoostDictionary;
                currentClip_ = kBoostClip;
                dictPtr = const_cast<char*>(currentDictionary_);
                clipPtr = const_cast<char*>(currentClip_);
            } else {
                return;
            }
        } else {
            return;
        }
    }

    if (ENTITY::IS_ENTITY_PLAYING_ANIM(player, dictPtr, clipPtr, 3)) {
        if (state == FlightState::Superboost) {
            const float phase = computeNormalizedPhase(
                player, currentDictionary_, currentClip_, superboostFreezeSeconds_);
            ENTITY::SET_ENTITY_ANIM_CURRENT_TIME(player, dictPtr, clipPtr, phase);
            ENTITY::SET_ENTITY_ANIM_SPEED(player, dictPtr, clipPtr, 0.0f);
        }
        return;
    }

    if (state == FlightState::Superboost) {
        playSuperboostFrozenAtOneSecond(player, currentDictionary_, currentClip_, superboostFreezeSeconds_);
    } else {
        playLoop(player, currentDictionary_, currentClip_);
    }
}

void AnimationController::shutdown() noexcept {
    currentDictionary_ = nullptr;
    currentClip_ = nullptr;
    currentState_ = FlightState::Grounded;
    lastCheckMs_ = 0;
    hasCurrentAnimation_ = false;
    animationAttemptStartedMs_ = 0;
}
} // namespace superman
