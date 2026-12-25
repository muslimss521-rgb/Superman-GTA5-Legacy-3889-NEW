#include "animation/animation_controller.h"

#include <Windows.h>

#include "natives.h"

namespace superman {
namespace {
constexpr std::uint64_t kAnimationCheckIntervalMs = 100;
constexpr int kLoopFlag = 1; // ANIM_FLAG_LOOPING

struct AnimationEntry {
    const char* dictionary;
    const char* clip;
};

AnimationEntry animationForState(FlightState state) noexcept {
    switch (state) {
    case FlightState::Hover:
        // The repository currently contains gtaxdev@anim.ycd for hover.
        return {"gtaxdev@anim", "anim"};
    case FlightState::Boost:
        return {"gtaxdev@boost_anim", "boost_anim"};
    case FlightState::Superboost:
        return {"gtaxdev@superboost_anim", "superboost_anim"};
    default:
        return {nullptr, nullptr};
    }
}
} // namespace

void AnimationController::update(Ped player, FlightState state, bool flying) {
    if (!flying) {
        // Stop only the animation owned by this controller when flight ends.
        if (hasCurrentAnimation_ && player != 0 &&
            ENTITY::DOES_ENTITY_EXIST(player)) {
            TASK::STOP_ANIM_TASK(
                player,
                const_cast<char*>(currentDictionary_),
                const_cast<char*>(currentClip_),
                0.0f
            );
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

    const std::uint64_t now = GetTickCount64();
    if (!stateChanged && now - lastCheckMs_ < kAnimationCheckIntervalMs) {
        return;
    }

    lastCheckMs_ = now;
    currentState_ = state;
    currentDictionary_ = desired.dictionary;
    currentClip_ = desired.clip;
    hasCurrentAnimation_ = true;

    if (!STREAMING::HAS_ANIM_DICT_LOADED(const_cast<char*>(currentDictionary_))) {
        STREAMING::REQUEST_ANIM_DICT(const_cast<char*>(currentDictionary_));
        return;
    }

    // Do not restart a healthy loop: only issue TASK_PLAY_ANIM after GTA
    // has actually interrupted or replaced the requested animation.
    if (ENTITY::IS_ENTITY_PLAYING_ANIM(
            player,
            const_cast<char*>(currentDictionary_),
            const_cast<char*>(currentClip_),
            3)) {
        return;
    }

    TASK::TASK_PLAY_ANIM(
        player,
        const_cast<char*>(currentDictionary_),
        const_cast<char*>(currentClip_),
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

void AnimationController::shutdown() noexcept {
    currentDictionary_ = nullptr;
    currentClip_ = nullptr;
    currentState_ = FlightState::Grounded;
    lastCheckMs_ = 0;
    hasCurrentAnimation_ = false;
}
}
