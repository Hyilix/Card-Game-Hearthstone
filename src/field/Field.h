#pragma once

#include <vector>

#include "cards/Card.h"

class Field {
    public:
        Field();
        ~Field();

        std::vector<Card *> get_cards();

    private:
        std::vector<Card *> cards;
};
