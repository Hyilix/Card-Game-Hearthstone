#include "Color.h"

using namespace color;

// Color::Color() {
//     r = 0;
//     g = 0;
//     b = 0;
// }
//
// Color::Color(glm::uint8_t _r, glm::uint8_t _g, glm::uint8_t _b) {
//     r = _r;
//     g = _g;
//     b = _b;
// }
//
// Color::~Color() {
//
// }

Color Color::from_normalized(float _r, float _g, float _b) {
    return Color(to_byte(_r), to_byte(_g), to_byte(_b));
}

Color Color::from_normalized(const glm::vec3 &v) {
    return Color(v.x, v.y, v.z);
}

float Color::normalize_r() const {
    return (float)r / MAX_VAL;
}

float Color::normalize_g() const {
    return (float)g / MAX_VAL;
}

float Color::normalize_b() const {
    return (float)b / MAX_VAL;
}

glm::uint8_t Color::from_normal_r() {
    return to_byte(r);
}

glm::uint8_t Color::from_normal_g() {
    return to_byte(g);
}

glm::uint8_t Color::from_normal_b() {
    return to_byte(b);
}

glm::vec3 Color::to_vec3() const {
    return glm::vec3(normalize_r(), normalize_g(), normalize_b());
}

glm::uint8_t Color::to_byte(float val) {
    return (glm::uint8_t)(val * Color::MAX_VAL);
}
