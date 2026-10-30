#pragma once

#include <vector>

#include "utils/glm_utils.h"

#include "cards/Card.h"
#include "heroes/Hero.h"
#include "field/Field.h"

#define MANA_CAP 10

class Player {
    public:
        Player();
        ~Player();

        Field *get_field();

        void add_mana(glm::uint8_t amount = 1);

    private:
        glm::uint8_t mana_max;
        glm::uint8_t mana;

        Hero *hero;
        Field *field;
        std::vector<Card *> deck;
        std::vector<Card *> pile;
};
