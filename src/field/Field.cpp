#include "Field.h"

Field::Field() {
}

Field::~Field() {
    // Clear all cards
    for (Unit *c : units) {
        delete c;
    }
}

std::vector<Unit *> Field::get_units() {
    return units;
}

void Field::add_unit(Unit *unit) {
    units.push_back(unit);
}

bool Field::has_tank() {
    for (Unit *u : units) {
        if (u->is_tank() && !u->has_been_silenced()) {
            return true;
        }
    }
    return false;
}

void Field::add_shield(int amount) {
    for (Unit *u : units) {
        u->set_shield(amount);
    }
}

std::vector<Unit *> Field::get_ready_units() {
    std::vector<Unit *> ready_units;

    for (Unit *u : units) {
        if (!u->is_dead()) {
            if (u->can_be_used()) {
                ready_units.push_back(u);
            }
        }
    }

    return ready_units;
}

std::vector<Unit *> Field::get_legal_targets() {
    std::vector<Unit *> ready_units;

    bool tank_present = has_tank();

    for (Unit *u : units) {
        if (!u->is_dead()) {
            if (tank_present && u->is_tank_active()) {
                ready_units.push_back(u);
            } else if (!tank_present) {
                ready_units.push_back(u);
            }
        }
    }

    return ready_units;
}

void Field::check_dead_units() {
    for (size_t i = units.size(); i-- > 0; ) {
        if (units[i]->is_dead()) {
            units[i]->handle_death();

            TweenSystem::instance().add(this, 0.3f, Ease::Linear,
                [=](float t) {},
                [=]() {
                    delete units[i];
                    units.erase(units.begin() + i);
                });
        }
    }
}
