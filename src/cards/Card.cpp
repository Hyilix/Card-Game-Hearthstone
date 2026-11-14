#include "Card.h"

Card::Card(CardID id, ComplexShape *texture) {
    def = &cards::get(id);
    shape = texture;

    anim = ShapeAnim();
}

Card::Card(Card *other) {
    def = &cards::get(other->get_def()->id);
    shape = other->get_shape();
}

Card::~Card() {

}

int Card::get_mana_cost() {
    return def->mana_cost;
}

Unit *Card::spawn_unit() {
    return new Unit(def, shape);
}

const CardDef *Card::get_def() {
    return def;
}

ComplexShape *Card::get_shape() {
    return shape;
}

bool Card::is_face_up() {
    return face_up;
}

void Card::reveal_face(bool reveal) {
    face_up = reveal;
}

int Card::card_value() {
    return def->stats.hp + def->stats.damage + (def->tank ? 2 : 0) + (def->lifesteal ? 2 : 0) + (def->charge ? 1 : 0) + (def->silence ? 1 : 0);
}
