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

    HeroDef(HeroID id, std::string name, Stats stats) : id(id), name(name), stats(stats) {}
};
