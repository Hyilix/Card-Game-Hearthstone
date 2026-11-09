#pragma once

#include <vector>
#include <stack>

#include "utils/glm_utils.h"

#include "cards/Card.h"
#include "heroes/Hero.h"
#include "field/Field.h"

class Player {
    public:
        static constexpr unsigned short MAX_DECK_SIZE = 7;
        static constexpr unsigned short MANA_CAP = 10;

        Player();
        ~Player();

        Field *get_field();

        void add_mana(glm::uint8_t amount = 1);
        void refill_mana();
        void assign_pile(std::vector<Card *> pile);

        Card *remove_card(int index);
        void add_to_field(int index, bool _damaged = false);
        void activate_units();
        void activate_one_unit(int index);

        std::stack<Card *> get_pile();
        std::vector<Card *> get_hand();
        glm::uint8_t get_mana();
        glm::uint8_t get_mana_max();

        void set_to_take(int val = 1);

        void take_new_card(bool force = false);

    private:
        glm::uint8_t mana_max;
        glm::uint8_t mana;

        int cards_to_take;

        Hero *hero;
        Field *field;
        std::vector<Card *> deck;
        std::stack<Card *> pile;
};
