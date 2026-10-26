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
