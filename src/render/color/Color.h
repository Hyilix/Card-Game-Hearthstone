#pragma once

#include "glm/glm.hpp"

class Color {
    public:
        static constexpr float MAX_VAL = 255.0f;

        Color();
        Color(glm::uint8_t _r, glm::uint8_t _g, glm::uint8_t _b);
        ~Color();

        static Color from_normalized(float _r, float _g, float _b);
        static Color from_normalized(const glm::vec3 &v);

        glm::uint8_t r;
        glm::uint8_t g;
        glm::uint8_t b;

        float normalize_r() const;
        float normalize_g() const;
        float normalize_b() const;

        glm::uint8_t from_normal_r();
        glm::uint8_t from_normal_g();
        glm::uint8_t from_normal_b();

        glm::vec3 to_vec3() const;

    private:
        static glm::uint8_t to_byte(float val);
};
