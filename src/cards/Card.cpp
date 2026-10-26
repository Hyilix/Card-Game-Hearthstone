#include "Card.h"

Card::Card() {
    max_hp = 0;
    hp = 0;
    max_shield = 0;
    shield = 0;
    damage = 0;
    mana_cost = 0;
}

Card::Card(int _hp, int _shield, int _damage, int _mana_cost) {
    max_hp = _hp;
    hp = _hp;
    max_shield = _shield;
    shield = _shield;
    damage = _damage;
    mana_cost = _mana_cost;
}

Card::~Card() {

}

void Card::take_damage(int amount, bool ignore_shield) {
    // Handle shield damage
    if (!ignore_shield) {
        int absorbed = std::min(amount, shield);
        shield -= absorbed;
        amount -= absorbed;
    }

    hp = glm::clamp(hp - amount, 0, max_hp);
}

void Card::heal_hp(int amount) {
    hp = glm::clamp(hp + amount, 0, max_hp);
}

void Card::heal_shield(int amount) {
    shield = glm::clamp(shield + amount, 0, max_shield);
}

bool Card::is_dead() {
    return hp <= 0;
}
