#pragma once

#include <vector>

#include "lab_m1/Tema1/src/cards/Card.h"

class Field {
    public:
        Field();
        ~Field();

        std::vector<Card *> get_cards();

    private:
        std::vector<Card *> cards;
};
