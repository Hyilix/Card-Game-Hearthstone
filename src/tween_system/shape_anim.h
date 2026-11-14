#pragma once

#include "render/color/Color.h"
#include "utils/glm_utils.h"
#include "transform2D.h"

struct ShapeAnim {
    glm::vec2 offset;
    float rotation;
    float scale;

    bool flash;
    color::Color flash_color;

    bool active;

    ShapeAnim(glm::vec2 offset = glm::vec2(0), float rotation = 0, float scale = 1, bool flash = false, color::Color flash_color = color::RED, bool active = false) :
        offset(offset), rotation(rotation), scale(scale), flash(flash), flash_color(flash_color), active(active) {}
};

namespace shape_anim {
    glm::mat3 anim_matrix(const ShapeAnim &a, glm::vec2 c);
}
