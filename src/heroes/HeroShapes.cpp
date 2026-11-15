#include "HeroShapes.h"
#include "core/gpu/mesh.h"

ComplexShape *hero_shapes::build(glm::ivec2 resolution, HeroID id) {
    ComplexShape *shape = new ComplexShape();

    const float HeroSX = (float)resolution.x * hero_shapes::SX_RATIO;
    const float HeroSY = (float)resolution.y * hero_shapes::SY_RATIO;

    const float innerCardSX = HeroSX * hero_shapes::INNER_BKGD_RATIO;
    const float innerCardSY = HeroSY * hero_shapes::INNER_BKGD_RATIO;

    float ShapeSize = HeroSX * hero_shapes::SHAPE_RATIO;

    const float y_ratio = 1.0f / 2;

    color::Color color_fill = color::CARD_OUTLINE;

    std::vector<Mesh *> shapes;

    switch (id) {
        case HeroID::Snowman:
            color_fill = color::SNOW;

            shapes.push_back(object2d::CreateCircle(
                "Eye_right",
                glm::vec2(HeroSX / 2 + HeroSX / 32, 2 * HeroSX / 5 + HeroSX / 6),
                HeroSX / 128,
                31,
                color::BLACK,
                true
            ));

            shapes.push_back(object2d::CreateCircle(
                "Eye_left",
                glm::vec2(HeroSX / 2 - HeroSX / 32, 2 * HeroSX / 5 + HeroSX / 6),
                HeroSX / 128,
                31,
                color::BLACK,
                true
            ));

            shapes.push_back(object2d::CreateCircle(
                "Button1",
                glm::vec2(HeroSX / 2, HeroSX / 7),
                HeroSX / 64,
                31,
                color::BLACK,
                true
            ));

            shapes.push_back(object2d::CreateCircle(
                "Button2",
                glm::vec2(HeroSX / 2, HeroSX / 7 + HeroSX / 12),
                HeroSX / 64,
                31,
                color::BLACK,
                true
            ));

            shapes.push_back(object2d::CreateCircle(
                "Button3",
                glm::vec2(HeroSX / 2, HeroSX / 7 + HeroSX / 6),
                HeroSX / 64,
                31,
                color::BLACK,
                true
            ));

            shapes.push_back(object2d::CreateCircle(
                "Button4",
                glm::vec2(HeroSX / 2, HeroSX / 7 + HeroSX / 4),
                HeroSX / 64,
                31,
                color::BLACK,
                true
            ));

            shapes.push_back(object2d::CreateCircle(
                "SnowD",
                glm::vec2(HeroSX / 2, HeroSX / 5),
                HeroSX / 6,
                31,
                color::WHITE,
                true
            ));

            shapes.push_back(object2d::CreateCircle(
                "SnowM",
                glm::vec2(HeroSX / 2, 2 * HeroSX / 5),
                HeroSX / 9,
                31,
                color::WHITE,
                true
            ));

            shapes.push_back(object2d::CreateCircle(
                "SnowU",
                glm::vec2(HeroSX / 2, 2 * HeroSX / 5 + HeroSX / 7),
                HeroSX / 16,
                31,
                color::WHITE,
                true
            ));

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

    for (auto mesh : shapes) {
        shape->add_mesh(mesh);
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
