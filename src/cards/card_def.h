#pragma once

#include <string>

#include "stats.h"

enum class CardID {
    // Vanilla
    Peasant,
    Levy,

    // Tank
    Giant,
    Golem,

    // Charge
    Knight,
    Bandit,

    // Lifesteal
    Vampire,
    Stalker,

    // Silence
    Archer,
    Ballista,

    NO_CARDS    // Used for counting and assigning back texture card
};

struct CardDef {
    CardID id;
    std::string name;
    Stats stats;
    int mana_cost;

    bool tank;
    bool lifesteal;
    bool charge;
    bool silence;

    CardDef(CardID id, std::string name, Stats stats, int mana_cost, bool tank = false, bool lifesteal = false, bool charge = false, bool silence = false)
        : id(id), name(name), stats(stats), mana_cost(mana_cost), tank(tank), lifesteal(lifesteal), charge(charge), silence(silence) {}
};
