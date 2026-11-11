#include "Hero.h"

Hero::Hero() : Unit() {
}

Hero::Hero(const HeroDef &def, ComplexShape *texture) {
    this->def = &def;

    hp = def.stats.hp;
    max_hp = hp;

    shield = def.stats.shield;

    damage = def.stats.damage;

    shape = texture;

    tank_ab = def.tank;
    lifesteal_ab = def.lifesteal;
    charge_ab = def.charge;
    silence_ab = def.silence;
}

bool Hero::is_hero() {
    return true;
}
