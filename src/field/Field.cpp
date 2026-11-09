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
