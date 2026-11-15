#include "HeroRegistry.h"

#include <array>

// Here you add different cards with stats
namespace {
    const std::array<HeroDef, (size_t)HeroID::NO_HEROES> DEFS = {{
        { HeroID::Snowman, "SnowMan", {30, 0, 0}, false, false, true, 7 },
        { HeroID::Queen, "Queen", {30, 0, 0}, true, false, false, 5 },
        { HeroID::Mage, "Mage", {30, 0, 0}, false, true, false, 8 },
    }};
}

const HeroDef &heroes::get(HeroID id) {
    return DEFS[(size_t)id];
}
