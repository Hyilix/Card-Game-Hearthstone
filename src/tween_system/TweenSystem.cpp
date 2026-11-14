#include "TweenSystem.h"

void TweenSystem::add(
    const void *owner,
    float duration,
    Ease ease,
    std::function<void(float)> apply,
    std::function<void()> on_finish,
    float delay
) {
    tweens.push_back({ owner, duration, delay, 0.0f, ease, apply, on_finish });
}

void TweenSystem::update(float dt) {
    for (size_t i = 0; i < tweens.size(); i++) {
        tweens[i].elapsed += dt;

        // This did not start yet, it has some delay
        if (tweens[i].elapsed < tweens[i].delay) {
            // i++;
            continue;
        }

        float k = std::min(1.0f, (tweens[i].elapsed - tweens[i].delay) / tweens[i].duration);
        tweens[i].apply(apply_ease(tweens[i].ease, k));

        if (k == 1) {
            std::function<void()> done = tweens[i].on_finish;

            tweens.erase(tweens.begin() + i);

            // Call on_finish if it's done
            if (done != nullptr) {
                done();
            }
        } else {
            // i++;
        }
    }
}

void TweenSystem::cancel(const void *owner) {
    tweens.erase(std::remove_if(tweens.begin(), tweens.end(),
                [owner](const Tween &t) { return owner == t.owner; }), tweens.end());
}

bool TweenSystem::busy() {
    return !tweens.empty();
}
