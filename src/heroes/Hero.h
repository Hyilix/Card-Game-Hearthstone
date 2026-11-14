#pragma once

#include "units/Unit.h"
#include "heroes/hero_def.h"

class Hero : public Unit {
    public:
        Hero();
        Hero(const HeroDef &def, ComplexShape *texture);

        bool is_hero() override;

    private:
        const HeroDef *def;



};
