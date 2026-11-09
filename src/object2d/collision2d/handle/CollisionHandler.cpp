#include "CollisionHandler.h"
#include "object2d/collision2d/collision2d.h"

CollisionHandler::CollisionHandler() {
}

CollisionHandler::~CollisionHandler() {

}

void CollisionHandler::update_card_size(glm::vec2 size) {
    card_sx = size.x;
    card_sy = size.y;
}

void CollisionHandler::update_mouse_position(int x, int y) {
    mouse_x = x;
    mouse_y = y;
}

int CollisionHandler::get_card_from_hand(std::vector<Card *> cards) {
    int i = 0;
    for (Card *c : cards) {
        auto corner = c->get_shape()->get_corner();

        if (collision2d::point_rectangle(mouse_x, mouse_y, corner.x, corner.y, card_sx, card_sy)) {
            return i;
        }

        i++;
    }

    return -1;
}

int CollisionHandler::get_unit_from_field(std::vector<Unit *> units) {
    int i = 0;

    for (Unit *u : units) {
        auto corner = u->get_shape()->get_corner();

        if (collision2d::point_rectangle(mouse_x, mouse_y, corner.x, corner.y, card_sx, card_sy)) {
            return i;
        }

        i++;
    }

    return -1;
}
