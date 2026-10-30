#pragma once

struct Stats {
    int hp;
    int shield;
    int damage;

    Stats(int hp = 0, int shield = 0, int damage = 0) : hp(hp), shield(shield), damage(damage) {}
};
