#include "Unit.h"
#include "object2d/object2d.h"
#include "tween_system/TweenSystem.h"

Unit::Unit() {

}

Unit::Unit(const CardDef *def, ComplexShape *texture) {
    anim = ShapeAnim();

    this->def = def;

    hp = def->stats.hp;
    max_hp = hp;

    shield = def->stats.shield;
    // shield = 3;

    damage = def->stats.damage;

    shape = texture;

    can_use = def->charge;

    tank_ab = def->tank;
    lifesteal_ab = def->lifesteal;
    charge_ab = def->charge;
    silence_ab = def->silence;
}

Unit::~Unit() {
    // delete shape;
    // delete def;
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

// const CardDef *Unit::get_def() {
//     return def;
// }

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

void Unit::set_shield(int amount) {
    shield = glm::clamp(amount, 0, 100);
}

bool Unit::is_dead() {
    return hp <= 0;
}

bool Unit::is_tank() {
    return tank_ab;
}

bool Unit::is_lifesteal() {
    return lifesteal_ab;
}

bool Unit::is_charge() {
    return charge_ab;
}

bool Unit::is_silence() {
    return silence_ab;
}

bool Unit::is_tank_active() {
    return tank_ab && !is_silenced;
}

bool Unit::is_lifesteal_active() {
    return lifesteal_ab && !is_silenced;
}

bool Unit::is_charge_active() {
    return charge_ab && !is_silenced;
}

bool Unit::is_silence_active() {
    return silence_ab && !is_silenced;
}

bool Unit::can_be_used() {
    return can_use;
}

bool Unit::has_been_silenced() {
    return is_silenced;
}

void Unit::activate(bool val) {
    can_use = val;
}

void Unit::resolve_combat(Unit *other) {
    this->activate(false);
    int damage_took = this->take_damage(other->get_damage());
    int damage_dealt = other->take_damage(this->get_damage());

    // If I am not silenced, attempt to silence the enemy
    if (!this->has_been_silenced() && this->silence_ab) {
        other->silence(is_silenced);
    }

    // Test for silence 
    // if (!this->has_been_silenced()) {
    //     other->silence(is_silenced);
    // }

    // Handle my lifesteal
    if (this->is_lifesteal() && !this->has_been_silenced()) {
        this->heal_hp(damage_dealt);
    }

    // Handle enemy lifesteal
    if (other->is_lifesteal() && !other->has_been_silenced()) {
        other->heal_hp(damage_took);
    }
}

void Unit::combat(Unit *other) {
    glm::vec2 from = shape->get_corner();
    glm::vec2 to = other->get_shape()->get_corner();
    glm::vec2 delta = (to - from);

    anim.active = true;
    TweenSystem::instance().add(this, 0.3f, Ease::OutQuad,
            [=](float t) {
                anim.offset = delta * t * 0.8f;
            },
            [=]() {
                resolve_combat(other);
                other->reciever_anims();
                TweenSystem::instance().add(this, 0.3f, Ease::InOutQuad,
                        [=](float t) {
                            anim.offset = delta * 0.8f * (1.0f - t);
                        },
                        [=]() {
                            anim.active = false;
                        });
            },
            0.05f);
}

void Unit::reciever_anims() {
    anim.active = true;
    TweenSystem::instance().add(this, 0.3f, Ease::Linear,
            [=](float t) {
                anim.rotation = sin(t) * (1.0f - t);
                anim.scale = 1 + sin(t) * (1.0f - t);
            },
            [=]() {
                TweenSystem::instance().add(this, 0.2f, Ease::Linear,
                    [=](float t) {
                        anim.rotation = sin(-t) * (1.0f - t);
                        anim.scale = 1 + sin(-t) * (1.0f - t);
                    },
                    [=]() {
                        anim.active = false;
                    });
            });
    anim.flash = true;
    TweenSystem::instance().add(this, 0.15f, Ease::Linear,
            [=](float t) {},
            [=]() {
                anim.flash = false;
            });
}

void Unit::handle_death() {
    anim.active = true;
    anim.flash = true;
    anim.flash_color = color::BLACK;
    TweenSystem::instance().add(this, 0.6f, Ease::Linear,
            [=](float t) {
                anim.rotation = t * object2d::PI_VAL * 3;
                anim.scale = (1.0f - t) * (1.0f - t);
            },
            [=]() {
                anim.active = false;
                anim.flash = false;
                anim.flash_color = color::RED;
            });
}

void Unit::silence(bool val) {
    is_silenced = true;
}

int Unit::unit_value() {
    return hp + damage + (is_tank_active() ? 2 : 0) + (is_lifesteal_active() ? 2 : 0) + (is_silence_active() ? 1 : 0);
}

bool Unit::is_hero() {
    return false;
}

ShapeAnim Unit::get_shapeanim() {
    return anim;
}
