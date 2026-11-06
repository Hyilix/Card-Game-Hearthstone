#include "CardRegistry.h"

#include <array>

// Here you add different cards with stats
namespace {
    const std::array<CardDef, (size_t)CardID::NO_CARDS> DEFS = {{
        // Vanilla
        { CardID::Peasant, "Peasant", {1, 0, 1}, 1 },
        { CardID::Levy, "Levy", {1, 0, 2}, 1 },

        // Tank
        { CardID::Giant, "Giant", {5, 0, 2}, 3, true },
        { CardID::Golem, "Golem", {3, 0, 1}, 2, true },

        // Charge
        { CardID::Knight, "Knight", {3, 0, 3}, 3, false, false, true },
        { CardID::Bandit, "Bandit", {1, 0, 4}, 4, false, false, true },

        // Lifesteal
        { CardID::Vampire, "Vampire", {6, 0, 2}, 5, false, true },
        { CardID::Stalker, "Stalker", {3, 0, 6}, 6, false, true },

        // Silence
        { CardID::Archer, "Archer", {1, 0, 2}, 2, false, false, false, true },
        { CardID::Ballista, "Ballista", {3, 0, 8}, 7, false, false, false, true },

    }};
}

const CardDef &cards::get(CardID id) {
    return DEFS[(size_t)id];
}
