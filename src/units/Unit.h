#pragma once

#include "object2d/complex_shape/ComplexShape.h"
#include "utils/glm_utils.h"

#include "stats.h"
#include "cards/card_def.h"
#include "tween_system/shape_anim.h"
#include "tween_system/TweenSystem.h"

class Unit {
    public:
        Unit();
        Unit(const CardDef *def, ComplexShape *texture);
        virtual ~Unit();

        ComplexShape *get_shape();
        int get_hp();
        int get_max_hp();
        int get_shield();
        int get_damage();
        // const CardDef *get_def();

        int take_damage(int amount, bool ignore_shield = false);
        int deal_damage(Unit *other, int amount, bool ignore_shield = false);
        void heal_hp(int amount);
        void heal_shield(int amount);
        void set_shield(int amount);

        bool is_dead();

        bool is_tank();
        bool is_lifesteal();
        bool is_silence();
        bool is_charge();

        bool is_tank_active();
        bool is_lifesteal_active();
        bool is_silence_active();
        bool is_charge_active();

        bool can_be_used();
        bool has_been_silenced();

        void activate(bool val = true);

        void combat(Unit *other);

        // Animation controls
        void reciever_anims();
        void handle_death();

        void silence(bool val = true);

        int unit_value();
        virtual bool is_hero();

        ShapeAnim get_shapeanim();

    protected:
        ShapeAnim anim;

        int max_hp;
        int hp;
        int shield;
        int damage;

        bool is_silenced = false;

        bool tank_ab = false;
        bool lifesteal_ab = false;
        bool charge_ab = false;
        bool silence_ab = false;

        ComplexShape *shape;

        void resolve_combat(Unit *other);

    private:
        const CardDef *def;
        bool can_use;
};
