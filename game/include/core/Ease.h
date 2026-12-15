#pragma once
#include <algorithm>

namespace Ease {

    // Starts slow, accelerates to the end
    constexpr float Out(float t) {
        // Clamp t in case the timer input goes out of range for some reason.
        // This prevents overshoots.
        t = std::clamp(t, 0.0f, 1.0f);
        // Standard cubic easing functionality:
        // Squaring a decimal that's less than 1 makes the value smaller.
        // This effect is more pronounced the lower the value of the decimal is,
        // and falls off as the value approaches 1.
        return t * t;
    }

    // Starts fast, decelerates to a gentle stop
    constexpr float In(float t) {
        t = std::clamp(t, 0.0f, 1.0f);
        // Flip the timer input, apply Ease::In, and flip it again.
        return 1.0f - Out(1.0f - t);
    }

    // Starts slow, speeds up through the middle, ends slow
    constexpr float OutIn(float t) {
        t = std::clamp(t, 0.0f, 1.0f);

        // Ease::In to 0.5f, then Ease::Out.
        if (t < 0.5f) {
            return 0.5f * In(t * 2.0f);
        }
        return 0.5f + 0.5f * Out((t - 0.5f) * 2.0f);
    }

    // Starts fast, slows down in the middle, speeds up to the end
    constexpr float InOut(float t) {
        t = std::clamp(t, 0.0f, 1.0f);

        // Ease::Out to 0.5f, then Ease::In.
        if (t < 0.5f) {
            return 0.5f * Out(t * 2.0f);
        }
        return 0.5f + 0.5f * In((t - 0.5f) * 2.0f);
    }

}