#pragma once

#include <iostream>

#include <utility>

#include "utils/glm_utils.h"

namespace collision2d {
    struct Rectangle {
        float x;
        float y;
        float w;
        float h;

        Rectangle(float x, float y, float w, float h) : x(x), y(y), w(w), h(h) {}

        glm::vec2 get_pos() {
            return glm::vec2(x, y);
        }

        glm::vec2 get_size() {
            return glm::vec2(w, h);
        }
    };

    // Line with Line collision that returns the intersection point
    std::pair<bool, glm::vec2> line_line(float x1, float y1, float x2, float y2,
                                        float x3, float y3, float x4, float y4);

    // Point in Rectangle that return wether or not the point is inside
    // Rectangle has the bottom-left corner as rx/ry
    bool point_rectangle(int x, int y, float rx, float ry, float w, float h);
    bool point_rectangle(int x, int y, Rectangle rect);
}
