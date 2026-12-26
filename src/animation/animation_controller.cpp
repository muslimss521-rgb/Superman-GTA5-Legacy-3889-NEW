#include "animation/animation_controller.h"

#include <Windows.h>

#include "natives.h"

namespace superman {
namespace {
constexpr int kLoopFlag = 9;         // AF_LOOPING | AF_NOT_INTERRUPTABLE
constexpr int kFrozenFrameFlag = 10; // AF_HOLD_LAST_FRAME | AF_NOT_INTERRUPTABLE
constexpr float kSuperboostTargetSeconds = 1.0f;
char kBoostDictionary[] = "gtaxdev@boost_anim";
char kBoostClip[] = "boost_anim";

struct AnimationEntry {
    const char* dictionary;
    const char* clip;
};

AnimationEntry animationForState(FlightState state) noexcept {
    switch (state) {
    case FlightState::Hover:
        return {"gtaxdev@hover_anim", "hover_anim"};
    case FlightState::Boost:
        return {kBoostDictionary, kBoostClip};
    case FlightState::Superboost:
        return {"gtaxdev@superboost_anim", "superboost_anim"};
    default:
        return {nullptr, nullptr};
    }
}

float computeNormalizedPhase(const char* dictionary, const char* clip, float targetSeconds) {
    // GET_ANIM_DURATION belongs to the STREAMING native namespace, not ENTITY.
    const float duration = STREAMING::GET_ANIM_DURATION(
        const_cast<char*>(dictionary),
        const_cast<char*>(clip)
    );
    if (duration <= 0.001f) {
        return 0.999f;
    }
    float phase = targetSeconds / duration;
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

void playFrozenAtSeconds(Ped player, const char* dictionary, const char* clip, float targetSeconds) {
    char* dictPtr = const_cast<char*>(dictionary);
    char* clipPtr = const_cast<char*>(clip);
    const float phase = computeNormalizedPhase(dictionary, clip, targetSeconds);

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
            if (superboostFallbackActive_) {
                AI::STOP_ANIM_TASK(player, kBoostDictionary, kBoostClip, 0.0f);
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
        currentDictionary_ != desired.dictionary ||
        currentClip_ != desired.clip;

    if (stateChanged) {
        if (hasCurrentAnimation_ && currentDictionary_ && currentClip_) {
            AI::STOP_ANIM_TASK(
                player,
                const_cast<char*>(currentDictionary_),
                const_cast<char*>(currentClip_),
                0.0f
            );
        }
        if (superboostFallbackActive_) {
            AI::STOP_ANIM_TASK(player, kBoostDictionary, kBoostClip, 0.0f);
        }

        currentState_ = state;
        currentDictionary_ = desired.dictionary;
        currentClip_ = desired.clip;
        hasCurrentAnimation_ = true;
        superboostFallbackActive_ = false;
        animationAttemptStartedMs_ = GetTickCount64();
    }

    if (superboostFallbackActive_) {
        if (!STREAMING::HAS_ANIM_DICT_LOADED(kBoostDictionary)) {
            STREAMING::REQUEST_ANIM_DICT(kBoostDictionary);
            return;
        }
        if (!ENTITY::IS_ENTITY_PLAYING_ANIM(
                player, kBoostDictionary, kBoostClip, 3)) {
            playLoop(player, kBoostDictionary, kBoostClip);
        }
        return;
    }

    char* dictPtr = const_cast<char*>(currentDictionary_);
    char* clipPtr = const_cast<char*>(currentClip_);

    if (!STREAMING::HAS_ANIM_DICT_LOADED(dictPtr)) {
        STREAMING::REQUEST_ANIM_DICT(dictPtr);

        if (state == FlightState::Superboost &&
            GetTickCount64() - animationAttemptStartedMs_ >= 1000) {
            if (!STREAMING::HAS_ANIM_DICT_LOADED(kBoostDictionary)) {
                STREAMING::REQUEST_ANIM_DICT(kBoostDictionary);
            } else {
                playLoop(player, kBoostDictionary, kBoostClip);
                superboostFallbackActive_ = true;
            }
        }
        return;
    }

    if (ENTITY::IS_ENTITY_PLAYING_ANIM(player, dictPtr, clipPtr, 3)) {
        if (state == FlightState::Superboost) {
            const float phase = computeNormalizedPhase(
                currentDictionary_, currentClip_, kSuperboostTargetSeconds);
            ENTITY::SET_ENTITY_ANIM_CURRENT_TIME(player, dictPtr, clipPtr, phase);
            ENTITY::SET_ENTITY_ANIM_SPEED(player, dictPtr, clipPtr, 0.0f);
        }
        return;
    }

    if (state == FlightState::Superboost &&
        GetTickCount64() - animationAttemptStartedMs_ >= 500) {
        if (!STREAMING::HAS_ANIM_DICT_LOADED(kBoostDictionary)) {
            STREAMING::REQUEST_ANIM_DICT(kBoostDictionary);
            return;
        }
        playLoop(player, kBoostDictionary, kBoostClip);
        superboostFallbackActive_ = true;
        return;
    }

    if (state == FlightState::Superboost) {
        playFrozenAtSeconds(player, currentDictionary_, currentClip_, kSuperboostTargetSeconds);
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
    superboostFallbackActive_ = false;
    animationAttemptStartedMs_ = 0;
}
} // namespace superman
