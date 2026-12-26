#include "animation/animation_controller.h"

#include <Windows.h>

#include "natives.h"

namespace superman {
namespace {
constexpr int kLoopFlag = 9; // AF_LOOPING | AF_NOT_INTERRUPTABLE; do not mark as AF_SECONDARY

struct AnimationEntry {
    const char* dictionary;
    const char* clip;
};

AnimationEntry animationForState(FlightState state) noexcept {
    switch (state) {
    case FlightState::Hover:
        // Match the Hover dictionary and clip names in the streamed DLC YCD.
        return {"gtaxdev@hover_anim", "hover_anim"};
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
            AI::STOP_ANIM_TASK(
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

    // When the flight mode changes, explicitly stop the previous clip first.
    // Otherwise GTA can keep the Boost task alive while Superboost is requested.
    if (stateChanged && hasCurrentAnimation_ && currentDictionary_ && currentClip_) {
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

    if (!STREAMING::HAS_ANIM_DICT_LOADED(const_cast<char*>(currentDictionary_))) {
        STREAMING::REQUEST_ANIM_DICT(const_cast<char*>(currentDictionary_));
        return;
    }

    // Re-issue only the requested full-body looping clip when it is not active.
    // Loop + not-interruptable keeps the full-body flight pose from being replaced
    // by ambient falling/locomotion tasks. AF_SECONDARY (32) is intentionally omitted.
    // Blend-in/out are deliberately high enough
    // to replace the default walking/falling locomotion cleanly.
    if (ENTITY::IS_ENTITY_PLAYING_ANIM(
            player,
            const_cast<char*>(currentDictionary_),
            const_cast<char*>(currentClip_),
            3)) {
        return;
    }

    AI::TASK_PLAY_ANIM(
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
