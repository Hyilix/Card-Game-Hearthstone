#pragma once

#include "object2d/complex_shape/ComplexShape.h"
#include "utils/glm_utils.h"

#include "stats.h"
#include "cards/card_def.h"

class Unit {
    public:
        Unit();
        Unit(const CardDef &def, ComplexShape *texture);
        ~Unit();

        ComplexShape *get_shape();
        int get_hp();
        int get_max_hp();
        int get_shield();
        int get_damage();

        int take_damage(int amount, bool ignore_shield = false);
        int deal_damage(Unit *other, int amount, bool ignore_shield = false);
        void heal_hp(int amount);
        void heal_shield(int amount);

        bool is_dead();
        bool can_be_used();

        void activate(bool val = true);

    private:
        int max_hp;
        int hp;
        int shield;
        int damage;

        bool can_use;

        ComplexShape *shape;
};
