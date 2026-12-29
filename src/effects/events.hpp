#pragma once
namespace BW::Fx {
// One frame of notifications from the movement controller. Never infer a
// touchdown from proximity to the ground or from an interrupted animation.
struct Events {
    bool launch,impact,soft,running;
    float speed;
    V along;
} events;
}
