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

    do_damage = this->def->do_damage;
    do_mana_reduction = this->def->do_mana_reduction;
    do_shield_gain = this->def->do_shield_gain;
    hp_trigger = this->def->hp_trigger;
}

bool Hero::is_hero() {
    return true;
}

bool Hero::get_do_damage() {
    return do_damage;
}

bool Hero::get_do_mana_reduction() {
    return do_mana_reduction;
}

bool Hero::get_do_shield_gain() {
    return do_shield_gain;
}

int Hero::get_hp_trigger() {
    return hp_trigger;
}

void Hero::update_hero_local_ability() {
    if (do_damage) {
        this->damage = (get_max_hp() - get_hp()) / hp_trigger;
    }
}
