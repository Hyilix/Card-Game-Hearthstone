#pragma once

#include "units/Unit.h"
#include "heroes/hero_def.h"

class Hero : public Unit {
    public:
        Hero();
        Hero(const HeroDef &def, ComplexShape *texture);

        bool is_hero() override;

        bool get_do_damage();
        bool get_do_mana_reduction();
        bool get_do_shield_gain();
        int get_hp_trigger();

        void update_hero_local_ability();

    private:
        const HeroDef *def;

        bool do_damage; // Queen
        bool do_mana_reduction; // Mage
        bool do_shield_gain; // Snowman
        int hp_trigger;

};
