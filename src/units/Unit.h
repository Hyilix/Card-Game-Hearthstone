#pragma once

#include "utils/glm_utils.h"

#include "stats.h"
#include "cards/card_def.h"

class Unit {
    public:
        Unit();
        Unit(const CardDef &def);
        ~Unit();

        int take_damage(int amount, bool ignore_shield = false);
        int deal_damage(Unit *other, int amount, bool ignore_shield = false);
        void heal_hp(int amount);
        void heal_shield(int amount);

        bool is_dead();

    private:
        int max_hp;
        int max_shield;

        int hp;
        int shield;
        int damage;
};
