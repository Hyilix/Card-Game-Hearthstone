#pragma once

#include <string>

#include "stats.h"

enum class HeroID {
    Snowman,
    Queen,
    Mage,

    NO_HEROES,  // Used for counting
};

struct HeroDef {
    HeroID id;
    std::string name;
    Stats stats;

    bool tank = false;
    bool lifesteal = false;
    bool charge = false;
    bool silence = false;

    // Hero special abilities
    bool do_damage; // Queen
    bool do_mana_reduction; // Mage
    bool do_shield_gain; // Snowman
    int hp_trigger = 8;

    HeroDef(HeroID id, std::string name, Stats stats, bool do_damage, bool do_mana_reduction, bool do_shield_gain, int hp_trigger) :
        id(id), name(name), stats(stats), do_damage(do_damage), do_mana_reduction(do_mana_reduction), do_shield_gain(do_shield_gain), hp_trigger(hp_trigger) {}
};
