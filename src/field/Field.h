#pragma once

#include <string>
#include <vector>

#include "core/gpu/mesh.h"

#include "units/Unit.h"
#include "render/color/Color.h"
#include "object2d/object2d.h"

#include "tween_system/TweenSystem.h"

class Field {
    public:
        Field();
        ~Field();

        std::vector<Unit *> get_units();
        void add_unit(Unit *unit);
        bool has_tank();

        void add_shield(int amount);

        std::vector<Unit *> get_legal_targets();
        std::vector<Unit *> get_ready_units();

        void check_dead_units();

    private:
        std::vector<Unit *> units;
};
