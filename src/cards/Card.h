#pragma once

#include "utils/glm_utils.h"

class Card {
    public:
        Card();
        Card(int _hp, int _shield, int _damage, int _mana_cost);
        virtual ~Card();

        void take_damage(int amount, bool ignore_shield);
        void heal_hp(int amount);
        void heal_shield(int amount);

        bool is_dead();

    protected:
        int max_hp;
        int hp;

        int max_shield;
        int shield;

        int damage;

        int mana_cost;

};
