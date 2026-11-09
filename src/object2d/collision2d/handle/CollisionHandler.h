#pragma once

#include <vector>

#include "utils/glm_utils.h"

#include "object2d/collision2d/collision2d.h"
#include "cards/Card.h"
#include "units/Unit.h"

class CollisionHandler {
    public:
        CollisionHandler();
        ~CollisionHandler();

        void update_card_size(glm::vec2 size);
        void update_mouse_position(int x, int y);

        int get_card_from_hand(std::vector<Card *> cards);
        int get_unit_from_field(std::vector<Unit *> units);

    private:
        float card_sx;
        float card_sy;

        int mouse_x;
        int mouse_y;
};
