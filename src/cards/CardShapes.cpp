#include "CardShapes.h"
#include "object2d/object2d.h"
#include "render/color/Color.h"

// TODO: Add different shapes based on all id's
// TODO: Make a paper field to write on it what it is
// TODO: Make a way to display Mana, Health, Shield, Attack (if necessary per card)
ComplexShape *card_shapes::build(glm::ivec2 resolution, CardID id) {
    ComplexShape *shape = new ComplexShape();

    const float CardSX = (float)resolution.x * card_shapes::SX_RATIO;
    const float CardSY = (float)resolution.y * card_shapes::SY_RATIO;

    const float innerCardSX = CardSX * card_shapes::INNER_BKGD_RATIO;
    const float innerCardSY = CardSY * card_shapes::INNER_BKGD_RATIO;

    Mesh *outline = object2d::CreateRectangle(
            "card_outline",
            glm::vec2(0, 0),
            CardSX, CardSY,
            color::CARD_OUTLINE,
            true
        );
    shape->add_mesh(outline);

    // TODO: Background depends on the id
    Mesh *background = object2d::CreateRectangle(
            "card_background",
            glm::vec2((CardSX - innerCardSX) / 2, (CardSY - innerCardSY) / 2),
            innerCardSX, innerCardSY,
            color::CARD_BACKGROUND,
            true
        );
    shape->add_mesh(background);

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

    // General texture
    Mesh *outline = object2d::CreateRectangle(
            "card_outline",
            glm::vec2(0, 0),
            CardSX, CardSY,
            color::CARD_OUTLINE,
            true
        );
    shape->add_mesh(outline);

    Mesh *background = object2d::CreateRectangle(
            "card_background",
            glm::vec2((CardSX - innerCardSX) / 2, (CardSY - innerCardSY) / 2),
            innerCardSX, innerCardSY,
            color::CARD_BACK_BACKGROUND,
            true
        );
    shape->add_mesh(background);

    // Card back details
    Mesh *rect_straight_background = object2d::CreateRectangle(
            "card_straight_background",
            glm::vec2(CardSX / 2 - hex_radius_outline / 2 + 1, (CardSY - innerCardSY) / 2),
            hex_radius_outline, innerCardSY,
            color::CARD_BACK_OUTLINE,
            true
        );
    shape->add_mesh(rect_straight_background);

    Mesh *rect_straight_outline = object2d::CreateRectangle(
            "card_straight_outline",
            glm::vec2(CardSX / 2 - hex_radius_outline / 4, (CardSY - innerCardSY) / 2),
            hex_radius_outline / 2, innerCardSY,
            color::CARD_OUTLINE,
            true
        );
    shape->add_mesh(rect_straight_outline);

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

    Mesh *outline_hex = object2d::CreateHexagon(
            "card_hex_outline",
            glm::vec2(CardSX / 2, CardSY / 2),
            hex_radius_outline,
            color::CARD_BACK_OUTLINE,
            true
        );
    shape->add_mesh(outline_hex);

    Mesh *background_hex = object2d::CreateHexagon(
            "card_hex_background",
            glm::vec2(CardSX / 2, CardSY / 2),
            hex_radius_inner,
            color::CARD_OUTLINE,
            true
        );
    shape->add_mesh(background_hex);

    return shape;
}

