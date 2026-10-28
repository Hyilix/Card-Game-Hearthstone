#pragma once

#include <vector>

#include "cards/Card.h"
#include "heroes/Hero.h"
#include "field/Field.h"

class Player {
    public:
        Player();
        ~Player();

    private:
        int mana_max;
        int mana;

        Hero *hero;
        Field *field;
        std::vector<Card *> deck;
        std::vector<Card *> pile;
};
