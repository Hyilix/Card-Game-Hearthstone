#pragma once

#include <string>

#include "stats.h"

enum class CardID {
    Test,

    NO_CARDS};

struct CardDef {
    CardID id;
    std::string name;
    Stats stats;
    int mana_cost;

    bool tank;
    bool lifesteal;
    bool charge;

    CardDef(CardID id, std::string name, Stats stats, int mana_cost, bool tank = false, bool lifesteal = false, bool charge = false)
        : id(id), name(name), stats(stats), mana_cost(mana_cost), tank(tank), lifesteal(lifesteal), charge(charge) {}
};
