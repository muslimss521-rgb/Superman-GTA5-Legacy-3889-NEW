#pragma once
namespace superman {
struct Clip { const char* dict; const char* name; };
inline constexpr Clip kClips[] = {
    {"gtaxdev@hover_anim", "hover_anim"},
    {"gtaxdev@boost_anim", "boost_anim"},
    {"gtaxdev@superboost_anim", "superboost_anim"}
};
inline float posePhase(float seconds, float duration) {
    if (!(duration > .0001f) || !(seconds > 0.f)) return 0.f;
    float phase = seconds / duration;
    return phase < .999f ? phase : .999f;
}
}
