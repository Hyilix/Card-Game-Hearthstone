#include "collision2d.h"

std::pair<bool, glm::vec2> collision2d::line_line(float x1, float y1, float x2, float y2,
                                    float x3, float y3, float x4, float y4) {
    bool found = false;
    glm::vec2 point(0, 0);

    float uA = ((x4 - x3) * (y1 - y3) - (y4 - y3) * (x1 - x3)) / ((y4 - y3) * (x2 - x1) - (x4 - x3) * (y2 - y1));
    float uB = ((x2 - x1) * (y1 - y3) - (y2 - y1) * (x1 - x3)) / ((y4 - y3) * (x2 - x1) - (x4 - x3) * (y2 - y1));

    // std::cout << "Points: 1 -> " << x1 << " " << y1 << std::endl;
    // std::cout << "Points: 2 -> " << x2 << " " << y2 << std::endl;
    // std::cout << "Points: 3 -> " << x3 << " " << y3 << std::endl;
    // std::cout << "Points: 4 -> " << x4 << " " << y4 << std::endl;
    // std::cout << "uA = " << uA << " uB = " << uB << std::endl;

    if (uA >= 0 && uA <= 1 && uB >= 0 && uB <= 1) {
        found = true;
        point.x = x1 + (uA * (x2-x1));
        point.y = y1 + (uA * (y2-y1));
    }

    return std::pair<bool, glm::vec2>(found, point);
}

bool collision2d::point_rectangle(int x, int y, float rx, float ry, float w, float h) {
    return x >= rx && x <= rx + w && y >= ry && y <= ry + h;
}

bool collision2d::point_rectangle(int x, int y, Rectangle rect) {
    return x >= rect.x && x <= rect.x + rect.w && y >= rect.y && y <= rect.y + rect.h;
}
