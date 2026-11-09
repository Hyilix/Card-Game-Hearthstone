#include "Unit.h"

Unit::Unit() {

}

Unit::Unit(const CardDef &def, ComplexShape *texture) {
    hp = def.stats.hp;
    max_hp = hp;

    shield = def.stats.shield;

    damage = def.stats.damage;

    shape = texture;

    can_use = false;
}

Unit::~Unit() {

}

ComplexShape *Unit::get_shape() {
    return shape;
}

int Unit::get_hp() {
    return hp;
}

int Unit::get_max_hp() {
    return max_hp;
}

int Unit::get_shield() {
    return shield;
}

int Unit::get_damage() {
    return damage;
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
    shield = glm::clamp(shield + amount, 0, 100);
}

bool Unit::is_dead() {
    return hp <= 0;
}

bool Unit::can_be_used() {
    return can_use;
}

void Unit::activate(bool val) {
    can_use = val;
}
