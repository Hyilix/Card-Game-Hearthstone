#pragma once

#include "utils/glm_utils.h"
#include "transform2D.h"

struct ShapeAnim {
    glm::vec2 offset;
    float rotation;
    float scale;

    bool active;

    ShapeAnim(glm::vec2 offset = glm::vec2(0), float rotation = 0, float scale = 1, bool active = false) :
        offset(offset), rotation(rotation), scale(scale), active(active) {}
};

namespace shape_anim {
    glm::mat3 anim_matrix(const ShapeAnim &a, glm::vec2 c);
}
