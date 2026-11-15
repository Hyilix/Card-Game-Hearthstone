#pragma once

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"

#include "object2d/complex_shape/ComplexShape.h"
#include "object2d/object2d.h"
#include "heroes/hero_def.h"
#include "render/color/Color.h"

namespace hero_shapes {
    constexpr float SX_RATIO = 1.0f / 6.0f;
    constexpr float SY_RATIO = 1.0f / 4.0f;

    constexpr float INNER_BKGD_RATIO = 15.0f / 16.0f;

    constexpr float SHAPE_RATIO = 1.0f / 2;

    ComplexShape *build(glm::ivec2 resolution, HeroID id);
}
