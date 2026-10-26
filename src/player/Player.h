#pragma once

#include <vector>

#include "lab_m1/Tema1/src/cards/Card.h"
#include "lab_m1/Tema1/src/heroes/Hero.h"
#include "lab_m1/Tema1/src/field/Field.h"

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
