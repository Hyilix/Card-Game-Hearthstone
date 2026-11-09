#pragma once

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"

#include "object2d/complex_shape/ComplexShape.h"
#include "object2d/object2d.h"
#include "cards/card_def.h"
#include "render/color/Color.h"

namespace card_shapes {
    // Ratio out of the resolution given
    constexpr float SX_RATIO = 1.0f / 14.0f;
    constexpr float SY_RATIO = 1.0f / 5.0f;

    constexpr float SHAPE_RATIO = 1.0f / 2;

    constexpr float INNER_BKGD_RATIO = 15.0f / 16.0f;

    // Build the card texture based on the id
    ComplexShape *build(glm::ivec2 resolution, CardID id);

    // Build the back of the card texture
    ComplexShape *build_back(glm::ivec2 resolution);

    // Build the highlight of the card texture
    ComplexShape *build_highlight(glm::ivec2 resolution);
}
