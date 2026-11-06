#pragma once

#include <string>
#include <vector>

#include "core/gpu/mesh.h"

#include "cards/Card.h"
#include "render/color/Color.h"
#include "object2d/object2d.h"

class Field {
    public:
        Field();
        ~Field();

        std::vector<Card *> get_cards();
        void add_card(Card *card);

    private:
        std::vector<Card *> cards;
};
