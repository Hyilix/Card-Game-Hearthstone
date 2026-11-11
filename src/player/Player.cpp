#include "Player.h"
#include "glm/fwd.hpp"
#include <vector>

Player::Player() {
    mana_max = 1;
    mana = 1;

    cards_to_take = 0;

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

Hero *Player::get_hero() {
    return hero;
}

void Player::assign_hero(Hero *hero) {
    this->hero = hero;
}

void Player::add_mana(glm::uint8_t amount) {
    if (mana_max < MANA_CAP) {
        mana_max += amount;
    }

    mana = mana_max;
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

void Player::add_to_field(int index, bool _damaged) {
    printf("Attempt to add to field\n");
    if (field->get_units().size() < MAX_DECK_SIZE) {
        glm::uint8_t mana_cost = deck[index]->get_mana_cost();

        if (mana < mana_cost) {
            printf("Not enough mana\n");
            return;
        }
        mana -= mana_cost;

        auto card = remove_card(index);
        Unit *unit = card->spawn_unit();

        // For Testing
        if (_damaged) {
            unit->take_damage(1);
        }

        field->add_unit(unit);
        printf("Done\n");
    }
}

void Player::activate_units() {
    for (Unit *u : field->get_units()) {
        u->activate();
    }
}

void Player::refresh_silence_all() {
    for (Unit *u : field->get_units()) {
        u->silence(false);
    }
}

void Player::activate_one_unit(int index) {
    field->get_units()[index]->activate();
}

std::stack<Card *> Player::get_pile() {
    return pile;
}

std::vector<Card *> Player::get_hand() {
    return deck;
}

glm::uint8_t Player::get_mana() {
    return mana;
}

glm::uint8_t Player::get_mana_max() {
    return mana_max;
}

void Player::set_to_take(int val) {
    cards_to_take = val;
}

int Player::get_to_take() {
    return cards_to_take;
}

void Player::take_new_card(bool force) {
    if (!pile.empty() && deck.size() < MAX_DECK_SIZE && (cards_to_take >= 1 || force)) {
        deck.push_back(pile.top());
        pile.pop();

        if (!force) {
            cards_to_take--;
        }
    }
}

bool Player::combat(Player *other, Unit *my_unit, Unit *other_unit) {
    if (my_unit->can_be_used()) {
        // has_tank() takes into account if the unit is silenced or not
        if ((other->get_field()->has_tank() && other_unit->is_tank()) || !other->get_field()->has_tank()) {
            my_unit->combat(other_unit);
            return true;
        }
    }
    return false;
}

std::vector<Unit *> Player::get_ready_units() {
    return field->get_ready_units();
}

std::vector<Unit *> Player::get_legal_targets() {
    std::vector<Unit *> targets = field->get_legal_targets();
    bool tank_present = field->has_tank();

    if (!tank_present) {
        targets.push_back(hero);
    }

    return targets;
}
