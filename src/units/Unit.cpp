#include "Unit.h"

Unit::Unit() {

}

Unit::Unit(const CardDef &def) {
    hp = def.stats.hp;
    max_hp = hp;

    shield = def.stats.shield;
    max_shield = shield;

    damage = def.stats.damage;
}

Unit::~Unit() {

}

int Unit::take_damage(int amount, bool ignore_shield) {
    // Handle shield damage
    int prev_hp = hp;

    if (!ignore_shield) {
        int absorbed = std::min(amount, shield);
        shield -= absorbed;
        amount -= absorbed;
    }

    hp = glm::clamp(hp - amount, 0, max_hp);
    return prev_hp - hp;
}

int deal_damage(Unit *other, int amount, bool ignore_shield) {
    return other->take_damage(amount, ignore_shield);
}

void Unit::heal_hp(int amount) {
    hp = glm::clamp(hp + amount, 0, max_hp);
}

void Unit::heal_shield(int amount) {
    shield = glm::clamp(shield + amount, 0, max_shield);
}

bool Unit::is_dead() {
    return hp <= 0;
}
