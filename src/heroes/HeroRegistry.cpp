#include "HeroRegistry.h"

#include <array>

// Here you add different cards with stats
namespace {
    const std::array<HeroDef, (size_t)HeroID::NO_HEROES> DEFS = {{
        { HeroID::Snowman, "SnowMan", {30, 0, 0}, false, false, true },
        { HeroID::Queen, "Queen", {30, 0, 0}, true, false, false },
        { HeroID::Mage, "Mage", {30, 0, 0}, false, true, true },
    }};
}

const HeroDef &heroes::get(HeroID id) {
    return DEFS[(size_t)id];
}
