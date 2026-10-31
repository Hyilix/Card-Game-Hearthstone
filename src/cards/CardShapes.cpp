#include "CardShapes.h"
#include "render/color/Color.h"

// TODO: Add different shapes based on all id's
// TODO: Make a paper field to write on it what it is
// TODO: Make a way to display Mana, Health, Shield, Attack (if necessary per card)
ComplexShape *card_shapes::build(glm::ivec2 resolution, CardID id) {
    ComplexShape *shape = new ComplexShape();

    float CardSX = (float)resolution.x / 14.0f;
    float CardSY = (float)resolution.y / 4.5f;

    float inner_bkgd_ratio = 15.0f / 16.0f;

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
            glm::vec2((CardSX - CardSX * inner_bkgd_ratio) / 2, (CardSY - CardSY * inner_bkgd_ratio) / 2),
            CardSX * inner_bkgd_ratio, CardSY * inner_bkgd_ratio,
            color::CARD_BACKGROUND,
            true
        );
    shape->add_mesh(background);

    return shape;
}

// TODO: make a nice texture as the one on the paper
ComplexShape *card_shapes::build_back(glm::ivec2 resolution) {
    ComplexShape *shape = new ComplexShape();

    float CardSX = (float)resolution.x / 14.0f;
    float CardSY = (float)resolution.y / 5.0f;

    float inner_bkgd_ratio = 15.0f / 16.0f;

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
            glm::vec2((CardSX - CardSX * inner_bkgd_ratio) / 2, (CardSY - CardSY * inner_bkgd_ratio) / 2),
            CardSX * inner_bkgd_ratio, CardSY * inner_bkgd_ratio,
            color::CARD_BACK_BACKGROUND,
            true
        );
    shape->add_mesh(background);

    return shape;
}
