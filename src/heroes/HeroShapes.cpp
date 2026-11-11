#include "HeroShapes.h"

ComplexShape *hero_shapes::build(glm::ivec2 resolution, HeroID id) {
    ComplexShape *shape = new ComplexShape();

    const float HeroSX = (float)resolution.x * hero_shapes::SX_RATIO;
    const float HeroSY = (float)resolution.y * hero_shapes::SY_RATIO;

    const float innerCardSX = HeroSX * hero_shapes::INNER_BKGD_RATIO;
    const float innerCardSY = HeroSY * hero_shapes::INNER_BKGD_RATIO;

    color::Color color_fill = color::CARD_OUTLINE;

    switch (id) {
        case HeroID::Snowman:
            color_fill = color::SNOW;
            break;

        case HeroID::Queen:
            color_fill = color::ROSE;
            break;

        case HeroID::Mage:
            color_fill = color::PURPLE;
            break;

        default:
            color_fill = color::CARD_OUTLINE;
    }

    Mesh *background = object2d::CreateRectangle(
            "card_background",
            glm::vec2((HeroSX - innerCardSX) / 2, (HeroSY - innerCardSY) / 2),
            innerCardSX, innerCardSY,
            color_fill,
            true
        );
    shape->add_mesh(background);

    Mesh *outline = object2d::CreateRectangle(
            "card_outline",
            glm::vec2(0, 0),
            HeroSX, HeroSY,
            color::CARD_OUTLINE,
            true
        );
    shape->add_mesh(outline);

    return shape;
}
