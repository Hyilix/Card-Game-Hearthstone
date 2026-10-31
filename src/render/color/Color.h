#pragma once

#include "glm/glm.hpp"

namespace color {
    class Color {
        public:
            static constexpr float MAX_VAL = 255.0f;

            constexpr Color() : r(0), g(0), b(0) {}
            constexpr Color(glm::uint8_t _r, glm::uint8_t _g, glm::uint8_t _b) : r(_r), g(_g), b(_b) {}
            ~Color() = default;

            static Color from_normalized(float _r, float _g, float _b);
            static Color from_normalized(const glm::vec3 &v);

            glm::uint8_t r;
            glm::uint8_t g;
            glm::uint8_t b;

            float normalize_r() const;
            float normalize_g() const;
            float normalize_b() const;

            glm::vec3 to_vec3() const;

        private:
            static glm::uint8_t to_byte(float val);
    };

    // Some useful colors
    constexpr Color BLACK = Color(0, 0, 0);
    constexpr Color WHITE = Color(255, 255, 255);

    constexpr Color RED = Color(255, 0, 0);
    constexpr Color GREEN = Color(0, 255, 0);
    constexpr Color BLUE = Color(0, 0, 255);

    // Card standard colorrs
    constexpr Color CARD_OUTLINE = Color(40, 37, 38);
    constexpr Color CARD_BACKGROUND = Color(109, 102, 101);
    constexpr Color CARD_LABEL = Color(167, 150, 130);

    constexpr Color CARD_BACK_OUTLINE = Color(192, 192, 192);
    constexpr Color CARD_BACK_BACKGROUND = Color(69, 37, 76);

    // Table standard colors
    constexpr Color TALBE_BACKGROUND = Color(153, 100, 52);
    constexpr Color TABLE_OUTLINE = Color(80, 44, 25);
}
