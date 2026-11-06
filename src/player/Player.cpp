#include "Player.h"
#include <cstdio>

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
    while (!pile.empty()) {
        delete pile.top();
        pile.pop();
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

void Player::assign_pile(std::vector<Card *> pile) {
    for (Card *c : pile) {
        this->pile.push(new Card(c));
    }
}

Card *Player::remove_card(int index) {
    // size_t i = 0;
    // for (Card *c : deck) {
    //     std::cout << "Before index: " << i << " name: " << c->get_def()->name << std::endl;
    //     i++;
    // }

    Card *card = deck[index];

    deck.erase(deck.begin() + index);

    // i = 0;
    // for (Card *c : deck) {
    //     std::cout << "After index: " << i << " name: " << c->get_def()->name << std::endl;
    //     i++;
    // }

    return card;
}

std::stack<Card *> Player::get_pile() {
    return pile;
}

std::vector<Card *> Player::get_hand() {
    return deck;
}

void Player::take_new_card() {
    deck.push_back(pile.top());
    pile.pop();
}
