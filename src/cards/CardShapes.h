#pragma once

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"

#include "object2d/complex_shape/ComplexShape.h"
#include "object2d/object2d.h"
#include "cards/card_def.h"
#include "render/color/Color.h"

namespace card_shapes {
    // Build the card texture based on the id
    ComplexShape *build(glm::ivec2 resolution, CardID id);

    // Build the back of the card texture
    ComplexShape *build_back(glm::ivec2 resolution);
}
