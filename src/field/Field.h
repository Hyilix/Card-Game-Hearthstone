#pragma once

#include <string>
#include <vector>

#include "core/gpu/mesh.h"

#include "units/Unit.h"
#include "render/color/Color.h"
#include "object2d/object2d.h"

class Field {
    public:
        Field();
        ~Field();

        std::vector<Unit *> get_units();
        void add_unit(Unit *unit);

    private:
        std::vector<Unit *> units;
};
