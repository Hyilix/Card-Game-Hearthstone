#pragma once

#include "utils/glm_utils.h"

#include "units/Unit.h"
#include "cards/card_def.h"
#include "CardRegistry.h"

// TODO: Split Card and make a Unit inheriting from card, and make Hero a child of Unit
class Card {
    public:
        Card(CardID id);
        ~Card();

        int get_mana_cost();
        Unit *spawn_unit();

    private:
        const CardDef *def;
};
