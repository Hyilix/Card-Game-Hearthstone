#include "Field.h"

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

void Field::add_card(Card *card) {
    cards.push_back(card);
}
