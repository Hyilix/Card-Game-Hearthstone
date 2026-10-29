#include "Field.h"
#include "object2d/object2d.h"

Field::Field() {
}

Field::~Field() {
    // Clear all cards
    for (Card *c : cards) {
        delete c;
    }
}

std::vector<Card *> Field::get_cards() {
    return cards;
}

Mesh *Field::get_shape() {
    return shape;
}

Mesh *Field::create_shape(const std::string name, float length, float height) {
    shape = object2d::CreateRectangle(name, glm::vec2(0, 0), length, height, color::WHITE, true);

    this->name = name;
    this->length = length;
    this->height = height;

    return shape;
}
