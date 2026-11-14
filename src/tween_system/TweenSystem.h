#pragma once

#include <vector>
#include <algorithm>
#include <functional>

struct Tween {
    const void *owner;
    float duration;
    float delay;
    float elapsed;

    std::function<void(float)> apply;
    std::function<void()> on_finish;

    Tween(const void *owner, float duration, float delay, float elapsed,
            std::function<void(float)> apply, std::function<void()> on_finish) :
        owner(owner), duration(duration), delay(delay), elapsed(elapsed),
        apply(apply), on_finish(on_finish) {}
};

class TweenSystem {
    public:
        static TweenSystem &instance() {
            static TweenSystem inst;
            return inst;
        }

        void add(const void *owner, float duration, std::function<void(float)> apply,
                std::function<void()> on_finish = nullptr, float delay = 0.0f);

        void update(float dt);
        void cancel(const void *owner);

        bool busy();

    private:
        TweenSystem() = default;
        std::vector<Tween> tweens;
};
