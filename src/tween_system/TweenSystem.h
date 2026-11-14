#pragma once

#include <vector>
#include <algorithm>
#include <functional>

enum class Ease {
    Linear,
    OutQuad,
    InOutQuad
};

inline float apply_ease(Ease e, float t) {
    switch (e) {
        case Ease::OutQuad:
            return 1.0f - (1.0f - t) * (1.0f - t);
        case Ease::InOutQuad:
            return t < 0.5f ? 2 * t * t : 1.0f - 2 * (1.0f - t) * (1.0f - t);
        default:
            return t;
    }
}

struct Tween {
    const void *owner;
    float duration;
    float delay;
    float elapsed;

    Ease ease;

    std::function<void(float)> apply;
    std::function<void()> on_finish;

    Tween(const void *owner, float duration, float delay, float elapsed, Ease ease,
            std::function<void(float)> apply, std::function<void()> on_finish) :
        owner(owner), duration(duration), delay(delay), elapsed(elapsed), ease(ease),
        apply(apply), on_finish(on_finish) {}
};

class TweenSystem {
    public:
        static TweenSystem &instance() {
            static TweenSystem inst;
            return inst;
        }

        void add(const void *owner, float duration, Ease ease, std::function<void(float)> apply,
                std::function<void()> on_finish = nullptr, float delay = 0.0f);

        void update(float dt);
        void cancel(const void *owner);

        bool busy();

    private:
        TweenSystem() = default;
        std::vector<Tween> tweens;
};
