#include "CardRegistry.h"

#include <array>

// Here you add different cards with stats
namespace {
    const std::array<CardDef, (size_t)CardID::NO_CARDS> DEFS = {{
        { CardID::Test, "Test", {1, 0, 0}, 1 }
    }};
}

const CardDef &cards::get(CardID id) {
    return DEFS[(size_t)id];
}
