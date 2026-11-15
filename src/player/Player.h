#pragma once

#include <vector>
#include <stack>
#include <algorithm>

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
        Hero *get_hero();

        void assign_hero(Hero *hero);

        void add_mana(glm::uint8_t amount = 1);
        void refill_mana();
        void assign_pile(std::vector<Card *> pile);

        Card *remove_card(int index);
        void add_to_field(int index, bool _damaged = false);
        void activate_units();
        void refresh_silence_all();
        void activate_one_unit(int index);

        std::stack<Card *> get_pile();
        std::vector<Card *> get_hand();
        glm::uint8_t get_mana();
        glm::uint8_t get_mana_max();

        std::vector<Unit *> get_ready_units();
        std::vector<Unit *> get_legal_targets();

        void set_to_take(int val = 1);
        int get_to_take();

        void take_new_card(bool force = false);
        bool combat(Player *other, Unit *my_unit, Unit *other_unit);
        void check_dead_units();

    private:
        glm::uint8_t mana_max;
        glm::uint8_t mana;

        int cards_to_take;

        Hero *hero = nullptr;
        Field *field = nullptr;
        std::vector<Card *> deck;
        std::stack<Card *> pile;
};
