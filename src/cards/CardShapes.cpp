#include "CardShapes.h"
#include "object2d/complex_shape/ComplexShape.h"
#include "object2d/object2d.h"
#include "utils/math_utils.h"

// TODO: Add different shapes based on all id's
// TODO: Make a paper field to write on it what it is
// TODO: Make a way to display Mana, Health, Shield, Attack (if necessary per card)
ComplexShape *card_shapes::build(glm::ivec2 resolution, CardID id) {
    ComplexShape *shape = new ComplexShape();

    const float CardSX = (float)resolution.x * card_shapes::SX_RATIO;
    const float CardSY = (float)resolution.y * card_shapes::SY_RATIO;

    const float innerCardSX = CardSX * card_shapes::INNER_BKGD_RATIO;
    const float innerCardSY = CardSY * card_shapes::INNER_BKGD_RATIO;

    float ShapeSize = CardSX * card_shapes::SHAPE_RATIO;

    color::Color fill = color::CARD_OUTLINE;
    Mesh *card_shape = nullptr;

    float y_ratio = 1.0f / 2;

    switch (id) {
        // Vanilla
        case CardID::Peasant:
            fill = color::LIME;

            card_shape = object2d::CreateSquare(
                "Rectangle_Vanilla",
                glm::vec2(CardSX / 2 - ShapeSize * 7 / 16, CardSY * y_ratio - ShapeSize * 7 / 16),
                ShapeSize * 7 / 8,
                color::GRAY_LIGHT,
                true
            );

            break;
        case CardID::Levy:
            fill = color::GREEN;

            card_shape = object2d::CreateSquare(
                "Rectangle_Vanilla",
                glm::vec2(CardSX / 2 - ShapeSize * 7 / 16, CardSY * y_ratio - ShapeSize * 7 / 16),
                ShapeSize * 7 / 8,
                color::GRAY_LIGHT,
                true
            );

            break;

        // Tank
        case CardID::Giant:
            fill = color::ROSE;

            card_shape = object2d::CreateHexagon(
                "Hexagon_Tank",
                glm::vec2(CardSX / 2, CardSY * y_ratio),
                ShapeSize * cos(RADIANS(60.0f)),
                color::GRAY_LIGHT,
                true
            );

            break;
        case CardID::Golem:
            fill = color::GRAY_DARK;

            card_shape = object2d::CreateHexagon(
                "Hexagon_Tank",
                glm::vec2(CardSX / 2, CardSY * y_ratio),
                ShapeSize * cos(RADIANS(60.0f)),
                color::GRAY_LIGHT,
                true
            );

            break;

        // Charge
        case CardID::Knight:
            fill = color::PURPLE;

            card_shape = object2d::CreateCircle(
                "Rombus_Charge",
                glm::vec2(CardSX / 2, CardSY * y_ratio),
                ShapeSize * cos(RADIANS(60.0f)),
                4,
                color::GRAY_LIGHT,
                true
            );

            break;
        case CardID::Bandit:
            fill = color::BLUE;

            card_shape = object2d::CreateCircle(
                "Rombus_Charge",
                glm::vec2(CardSX / 2, CardSY * y_ratio),
                ShapeSize * cos(RADIANS(60.0f)),
                4,
                color::GRAY_LIGHT,
                true
            );

            break;

        // Lifesteal
        case CardID::Vampire:
            fill = color::RED;

            card_shape = object2d::CreateHeart(
                "Heart_Lifesteal",
                glm::vec2(CardSX / 2, CardSY * y_ratio),
                ShapeSize,
                30,
                color::GRAY_LIGHT,
                true
            );

            break;
        case CardID::Stalker:
            fill = color::PINK;

            card_shape = object2d::CreateHeart(
                "Heart_Lifesteal",
                glm::vec2(CardSX / 2, CardSY * y_ratio),
                ShapeSize,
                30,
                color::GRAY_LIGHT,
                true
            );

            break;

        // Silence
        case CardID::Archer:
            fill = color::ORANGE;

            card_shape = object2d::CreateCircle(
                "Circle_Silence",
                glm::vec2(CardSX / 2, CardSY * y_ratio),
                ShapeSize * cos(RADIANS(60.0f)),
                32,
                color::GRAY_LIGHT,
                true
            );

            break;
        case CardID::Ballista:
            fill = color::YELLOW;

            card_shape = object2d::CreateCircle(
                "Circle_Silence",
                glm::vec2(CardSX / 2, CardSY * y_ratio),
                ShapeSize * cos(RADIANS(60.0f)),
                32,
                color::GRAY_LIGHT,
                true
            );

            break;

        default:
            fill = color::CARD_OUTLINE;
            card_shape = object2d::CreateTriangle(
                "Trig_default",
                {
                glm::vec2(CardSX / 2, CardSY * y_ratio + ShapeSize / 2),
                glm::vec2(CardSX / 2 - ShapeSize / 2, CardSY * y_ratio),
                glm::vec2(CardSX / 2 + ShapeSize / 2, CardSY * y_ratio),
                },
                { color::RED, color::GREEN, color::BLUE },
                true
            );
    }
    shape->add_mesh(card_shape);

    Mesh *background = object2d::CreateRectangle(
            "card_background",
            glm::vec2((CardSX - innerCardSX) / 2, (CardSY - innerCardSY) / 2),
            innerCardSX, innerCardSY,
            fill,
            true
        );
    shape->add_mesh(background);

    Mesh *outline = object2d::CreateRectangle(
            "card_outline",
            glm::vec2(0, 0),
            CardSX, CardSY,
            color::CARD_OUTLINE,
            true
        );
    shape->add_mesh(outline);

    return shape;
}

// This whole thing's a mess
ComplexShape *card_shapes::build_back(glm::ivec2 resolution) {
    ComplexShape *shape = new ComplexShape();

    const float CardSX = (float)resolution.x * card_shapes::SX_RATIO;
    const float CardSY = (float)resolution.y * card_shapes::SY_RATIO;

    const float innerCardSX = CardSX * card_shapes::INNER_BKGD_RATIO;
    const float innerCardSY = CardSY * card_shapes::INNER_BKGD_RATIO;

    const float hex_radius_outline = CardSY / 8;
    const float hex_radius_inner = CardSY / 10;

    const float hex_outline_size = hex_radius_outline * sin(object2d::PI_VAL / 3);
    const float hex_outline_off = hex_radius_outline * cos(object2d::PI_VAL / 3);
    const float hex_inner_size = hex_radius_inner * sin(object2d::PI_VAL / 3);
    const float hex_inner_off = hex_radius_inner * cos(object2d::PI_VAL / 3);

    // Card back details
    Mesh *background_hex = object2d::CreateHexagon(
            "card_hex_background",
            glm::vec2(CardSX / 2, CardSY / 2),
            hex_radius_inner,
            color::CARD_OUTLINE,
            true
        );
    shape->add_mesh(background_hex);

    Mesh *outline_hex = object2d::CreateHexagon(
            "card_hex_outline",
            glm::vec2(CardSX / 2, CardSY / 2),
            hex_radius_outline,
            color::CARD_BACK_OUTLINE,
            true
        );
    shape->add_mesh(outline_hex);

    Mesh *rect_straight_outline = object2d::CreateRectangle(
            "card_straight_outline",
            glm::vec2(CardSX / 2 - hex_radius_outline / 4, (CardSY - innerCardSY) / 2),
            hex_radius_outline / 2, innerCardSY,
            color::CARD_OUTLINE,
            true
        );
    shape->add_mesh(rect_straight_outline);

    Mesh *rect_straight_background = object2d::CreateRectangle(
            "card_straight_background",
            glm::vec2(CardSX / 2 - hex_radius_outline / 2 + 1, (CardSY - innerCardSY) / 2),
            hex_radius_outline, innerCardSY,
            color::CARD_BACK_OUTLINE,
            true
        );
    shape->add_mesh(rect_straight_background);

    Mesh *rect_angled_outline1 = object2d::CreateRectangleRotatedCut(
            "card_angled_outline1",
            glm::vec2(CardSX / 2 + hex_inner_off, CardSY / 2 - hex_inner_size / 5),
            innerCardSX / 2 - hex_inner_off, hex_inner_size * 3 / 2,
            object2d::PI_VAL / 3,
            glm::vec2((CardSX - innerCardSX) / 2, (CardSY - innerCardSY) / 2),
            glm::vec2((CardSX - innerCardSX) / 2 + innerCardSX, (CardSY - innerCardSY) / 2 + innerCardSY),
            color::CARD_OUTLINE,
            true
        );
    shape->add_mesh(rect_angled_outline1);

    Mesh *rect_angled_background1 = object2d::CreateRectangleRotatedCut(
            "card_angled_background1",
            glm::vec2(CardSX / 2 + hex_outline_off, CardSY / 2),
            innerCardSX / 2 - hex_outline_off, hex_outline_size * 2,
            object2d::PI_VAL / 3,
            glm::vec2((CardSX - innerCardSX) / 2, (CardSY - innerCardSY) / 2),
            glm::vec2((CardSX - innerCardSX) / 2 + innerCardSX, (CardSY - innerCardSY) / 2 + innerCardSY),
            color::CARD_BACK_OUTLINE,
            true
        );
    shape->add_mesh(rect_angled_background1);

    Mesh *rect_angled_outline2 = object2d::CreateRectangleRotatedCut(
            "card_angled_outline2",
            glm::vec2(CardSX / 2 + hex_inner_off, CardSY / 2 + hex_inner_size / 5),
            innerCardSX / 2 - hex_inner_off, hex_inner_size * 3 / 2,
            -object2d::PI_VAL / 3,
            glm::vec2((CardSX - innerCardSX) / 2, (CardSY - innerCardSY) / 2),
            glm::vec2((CardSX - innerCardSX) / 2 + innerCardSX, (CardSY - innerCardSY) / 2 + innerCardSY),
            color::CARD_OUTLINE,
            true
        );
    shape->add_mesh(rect_angled_outline2);

    Mesh *rect_angled_background2 = object2d::CreateRectangleRotatedCut(
            "card_angled_background2",
            glm::vec2(CardSX / 2 + hex_outline_off, CardSY / 2),
            innerCardSX / 2 - hex_outline_off, hex_outline_size * 2,
            -object2d::PI_VAL / 3,
            glm::vec2((CardSX - innerCardSX) / 2, (CardSY - innerCardSY) / 2),
            glm::vec2((CardSX - innerCardSX) / 2 + innerCardSX, (CardSY - innerCardSY) / 2 + innerCardSY),
            color::CARD_BACK_OUTLINE,
            true
        );
    shape->add_mesh(rect_angled_background2);

    Mesh *rect_angled_outline3 = object2d::CreateRectangleRotatedCut(
            "card_angled_outline3",
            glm::vec2((CardSX - innerCardSX) / 2, CardSY - (CardSY - innerCardSY) / 2 - hex_outline_off / 1.5),
            innerCardSX / 2 - hex_inner_off, hex_inner_size * 3 / 2,
            -object2d::PI_VAL / 3,
            glm::vec2((CardSX - innerCardSX) / 2, (CardSY - innerCardSY) / 2),
            glm::vec2((CardSX - innerCardSX) / 2 + innerCardSX, (CardSY - innerCardSY) / 2 + innerCardSY),
            color::CARD_OUTLINE,
            true
        );
    shape->add_mesh(rect_angled_outline3);

    Mesh *rect_angled_background3 = object2d::CreateRectangleRotatedCut(
            "card_angled_background3",
            glm::vec2((CardSX - innerCardSX) / 2, CardSY - (CardSY - innerCardSY) / 2 - hex_outline_off / 1.5),
            innerCardSX / 2 - hex_outline_off, hex_outline_size * 2,
            -object2d::PI_VAL / 3,
            glm::vec2((CardSX - innerCardSX) / 2, (CardSY - innerCardSY) / 2),
            glm::vec2((CardSX - innerCardSX) / 2 + innerCardSX, (CardSY - innerCardSY) / 2 + innerCardSY),
            color::CARD_BACK_OUTLINE,
            true
        );
    shape->add_mesh(rect_angled_background3);

    Mesh *rect_angled_outline4 = object2d::CreateRectangleRotatedCut(
            "card_angled_outline4",
            glm::vec2((CardSX - innerCardSX) / 2, (CardSY - innerCardSY) / 2 + hex_outline_off / 1.5),
            innerCardSX / 2 - hex_inner_off, hex_inner_size * 3 / 2,
            object2d::PI_VAL / 3,
            glm::vec2((CardSX - innerCardSX) / 2, (CardSY - innerCardSY) / 2),
            glm::vec2((CardSX - innerCardSX) / 2 + innerCardSX, (CardSY - innerCardSY) / 2 + innerCardSY),
            color::CARD_OUTLINE,
            true
        );
    shape->add_mesh(rect_angled_outline4);

    Mesh *rect_angled_background4 = object2d::CreateRectangleRotatedCut(
            "card_angled_background4",
            glm::vec2((CardSX - innerCardSX) / 2, (CardSY - innerCardSY) / 2 + hex_outline_off / 1.5),
            innerCardSX / 2 - hex_outline_off, hex_outline_size * 2,
            object2d::PI_VAL / 3,
            glm::vec2((CardSX - innerCardSX) / 2, (CardSY - innerCardSY) / 2),
            glm::vec2((CardSX - innerCardSX) / 2 + innerCardSX, (CardSY - innerCardSY) / 2 + innerCardSY),
            color::CARD_BACK_OUTLINE,
            true
        );
    shape->add_mesh(rect_angled_background4);

    // General texture
    Mesh *background = object2d::CreateRectangle(
            "card_background",
            glm::vec2((CardSX - innerCardSX) / 2, (CardSY - innerCardSY) / 2),
            innerCardSX, innerCardSY,
            color::CARD_BACK_BACKGROUND,
            true
        );
    shape->add_mesh(background);

    Mesh *outline = object2d::CreateRectangle(
            "card_outline",
            glm::vec2(0, 0),
            CardSX, CardSY,
            color::CARD_OUTLINE,
            true
        );
    shape->add_mesh(outline);

    return shape;
}

ComplexShape *card_shapes::build_highlight(glm::ivec2 resolution) {
    ComplexShape *shape = new ComplexShape();

    const float CardSX = (float)resolution.x * card_shapes::SX_RATIO;
    const float CardSY = (float)resolution.y * card_shapes::SY_RATIO;

    Mesh *rect = object2d::CreateRectangle(
            "highlight",
            glm::vec2(0, 0),
            CardSX, CardSY,
            color::GOLD,
            false
        );
    shape->add_mesh(rect);

    return shape;
}
