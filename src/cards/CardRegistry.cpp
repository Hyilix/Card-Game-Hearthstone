#include "CardRegistry.h"

#include <array>

// Here you add different cards with stats
namespace {
    const std::array<CardDef, (size_t)CardID::NO_CARDS> DEFS = {{
        // Vanilla
        { CardID::Peasant, "Peasant", {1, 0, 1}, 1 },
        { CardID::Levy, "Levy", {2, 0, 1}, 1 },

        // Tank
        { CardID::Giant, "Giant", {2, 0, 5}, 3, true },
        { CardID::Golem, "Golem", {1, 0, 3}, 2, true },

        // Charge
        { CardID::Knight, "Knight", {3, 0, 3}, 3, false, false, true },
        { CardID::Bandit, "Bandit", {4, 0, 1}, 4, false, false, true },

        // Lifesteal
        { CardID::Vampire, "Vampire", {2, 0, 6}, 5, false, true },
        { CardID::Stalker, "Stalker", {6, 0, 3}, 6, false, true },

        // Silence
        { CardID::Archer, "Archer", {2, 0, 1}, 2, false, false, false, true },
        { CardID::Ballista, "Ballista", {8, 0, 3}, 7, false, false, false, true },

    }};
}

const CardDef &cards::get(CardID id) {
    return DEFS[(size_t)id];
}
