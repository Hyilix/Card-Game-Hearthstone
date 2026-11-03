#pragma once

#include <iostream>

#include <utility>

#include "utils/glm_utils.h"

namespace collision2d {
    std::pair<bool, glm::vec2> line_line(float x1, float y1, float x2, float y2,
                                        float x3, float y3, float x4, float y4);
}
