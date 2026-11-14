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
    // Basic colors
    constexpr Color BLACK = Color(0, 0, 0);
    constexpr Color GRAY_DARK = Color(96, 96, 96);
    constexpr Color GRAY_LIGHT = Color(196, 196, 196);
    constexpr Color WHITE = Color(255, 255, 255);

    // Simple colors
    constexpr Color RED = Color(200, 0, 0);
    constexpr Color GREEN = Color(0, 200, 0);
    constexpr Color LIME = Color(153, 255, 51);
    constexpr Color BLUE = Color(0, 0, 200);
    constexpr Color ORANGE = Color(204, 102, 0);
    constexpr Color PURPLE = Color(102, 0, 204);
    constexpr Color PINK = Color(255, 51, 255);
    constexpr Color YELLOW = Color(255, 255, 0);
    constexpr Color ROSE = Color(153, 0, 76);
    constexpr Color TEAL = Color(51, 255, 255);

    // More complex colors
    constexpr Color HARDWOOD = Color(147, 122, 98);
    constexpr Color SNOW = Color(160, 227, 246);
    constexpr Color GOLD = Color(255, 215, 0);

    // Card standard colorrs
    constexpr Color CARD_OUTLINE = Color(40, 37, 38);
    constexpr Color CARD_BACKGROUND = Color(109, 102, 101);
    constexpr Color CARD_LABEL = Color(167, 150, 130);

    constexpr Color CARD_BACK_OUTLINE = Color(130, 130, 130);
    constexpr Color CARD_BACK_BACKGROUND = Color(42, 42, 48);

    // Table standard colors
    constexpr Color TALBE_BACKGROUND = Color(153, 100, 52);
    constexpr Color TABLE_OUTLINE = Color(80, 44, 25);
}
