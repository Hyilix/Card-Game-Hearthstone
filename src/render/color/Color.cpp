#include "Color.h"

using namespace color;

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

glm::vec3 Color::to_vec3() const {
    return glm::vec3(normalize_r(), normalize_g(), normalize_b());
}

glm::uint8_t Color::to_byte(float val) {
    return (glm::uint8_t)(val * Color::MAX_VAL);
}
