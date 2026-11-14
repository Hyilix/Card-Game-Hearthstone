#pragma once

#include "utils/glm_utils.h"

#include "units/Unit.h"
#include "cards/card_def.h"
#include "CardRegistry.h"
#include "object2d/complex_shape/ComplexShape.h"

#include "tween_system/shape_anim.h"

class Card {
    public:
        Card(CardID id, ComplexShape *texture);
        Card(Card *other);
        ~Card();

        int get_mana_cost();
        Unit *spawn_unit();

        const CardDef *get_def();

        ComplexShape *get_shape();
        bool is_face_up();
        void reveal_face(bool reveal = true);

        int card_value();

    private:
        ShapeAnim anim;
        const CardDef *def;
        ComplexShape *shape;

        bool face_up = false;
};
