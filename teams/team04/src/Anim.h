// team04 - Cinema Multiplex
//
// Small tools for motion over time (slides 14 and 17): an easing function
// and a value that moves to a target with that easing.

#pragma once

#include <algorithm>

namespace team04 {

// Smoothstep easing: s(u) = u^2 (3 - 2u) for u in [0, 1].
// s(0) = 0 and s(1) = 1; its slope s'(u) = 6u(1 - u) is 0 at both ends, so
// a motion eased with it starts and stops gently (slow in, slow out).
inline float smoothstep(float u) {
    u = std::clamp(u, 0.0f, 1.0f);
    return u * u * (3.0f - 2.0f * u);
}

// The eased progress of a motion that starts at t0 and lasts `duration`
// seconds, at time t: 0 before it starts, 1 after it ends.
inline float easedProgress(float t, float t0, float duration) { return smoothstep((t - t0) / duration); }

// A value that moves to a target in `duration` seconds, eased with
// smoothstep. A new target mid-motion starts from the current value, so the
// part never jumps.
struct Tween {
    float value = 0.0f;
    float duration = 1.0f;
    float from = 0.0f, to = 0.0f;
    float u = 1.0f;  // progress 0..1 of the current motion; 1 = at rest

    void retarget(float target) {
        from = value;
        to = target;
        u = 0.0f;
    }

    void advance(float dt) {
        if (u >= 1.0f) return;
        u = std::min(1.0f, u + dt / duration);
        value = from + (to - from) * smoothstep(u);
    }
};

}  // namespace team04
