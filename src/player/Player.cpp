#include "Player.h"

Player::Player() {
    mana_max = 1;
    mana = 1;

    hero = new Hero();
    field = new Field();
}

Player::~Player() {
    delete hero;
    delete field;

    // Remove all cards from memory
    for (Card *c : deck) {
        delete c;
    }
    for (Card *c : pile) {
        delete c;
    }
}

Field *Player::get_field() {
    return field;
}

void Player::add_mana(glm::uint8_t amount) {
    if (mana_max < MANA_CAP) {
        mana_max += amount;
    }

    mana += amount;

    if (mana > mana_max) {
        mana = mana_max;
    }
}
