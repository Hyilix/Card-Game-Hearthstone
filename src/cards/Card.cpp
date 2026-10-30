#include "Card.h"

Card::Card(CardID id) {
    def = &cards::get(id);
}

Card::~Card() {

}

int Card::get_mana_cost() {
    return def->mana_cost;
}

Unit *Card::spawn_unit() {
    return new Unit(*def);
}

