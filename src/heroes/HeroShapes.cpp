#include "HeroShapes.h"
#include "core/gpu/mesh.h"
#include "object2d/object2d.h"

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

            shapes.push_back(object2d::CreateTriangle(
                "Snow_nose",
                { glm::vec2(HeroSX * 49 / 100, HeroSX * 55 / 100),
                  glm::vec2(HeroSX * 51 / 100, HeroSX * 55 / 100),
                  glm::vec2(HeroSX / 2,        HeroSX * 52 / 100) },
                color::ORANGE, true));

            shapes.push_back(object2d::CreateRectangle(
                "Snow_hat_top",
                glm::vec2(HeroSX * 45 / 100, HeroSX * 607 / 1000),
                HeroSX / 10, HeroSX * 8 / 100, color::BLACK, true));

            shapes.push_back(object2d::CreateRectangle(
                "Snow_hat_brim",
                glm::vec2(HeroSX * 42 / 100, HeroSX * 595 / 1000),
                HeroSX * 16 / 100, HeroSX * 12 / 1000, color::BLACK, true));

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
            // Crown
            shapes.push_back(object2d::CreateCircle(
                "Queen_gem",
                glm::vec2(HeroSX / 2, HeroSX * 66 / 100),
                HeroSX / 80, 31, color::RED, true));

            shapes.push_back(object2d::CreateTriangle(
                "Queen_crown_l",
                { glm::vec2(HeroSX * 41 / 100, HeroSX * 68 / 100),
                  glm::vec2(HeroSX * 47 / 100, HeroSX * 68 / 100),
                  glm::vec2(HeroSX * 44 / 100, HeroSX * 76 / 100) },
                color::YELLOW, true));

            shapes.push_back(object2d::CreateTriangle(
                "Queen_crown_m",
                { glm::vec2(HeroSX * 44 / 100, HeroSX * 68 / 100),
                  glm::vec2(HeroSX * 56 / 100, HeroSX * 68 / 100),
                  glm::vec2(HeroSX / 2,        HeroSX * 79 / 100) },
                color::YELLOW, true));

            shapes.push_back(object2d::CreateTriangle(
                "Queen_crown_r",
                { glm::vec2(HeroSX * 53 / 100, HeroSX * 68 / 100),
                  glm::vec2(HeroSX * 59 / 100, HeroSX * 68 / 100),
                  glm::vec2(HeroSX * 56 / 100, HeroSX * 76 / 100) },
                color::YELLOW, true));

            shapes.push_back(object2d::CreateRectangle(
                "Queen_crown_base",
                glm::vec2(HeroSX * 41 / 100, HeroSX * 64 / 100),
                HeroSX * 18 / 100, HeroSX * 4 / 100, color::YELLOW, true));

            // Face
            shapes.push_back(object2d::CreateCircle(
                "Queen_eye_l",
                glm::vec2(HeroSX * 46 / 100, HeroSX * 585 / 1000),
                HeroSX / 100, 31, color::BLACK, true));

            shapes.push_back(object2d::CreateCircle(
                "Queen_eye_r",
                glm::vec2(HeroSX * 54 / 100, HeroSX * 585 / 1000),
                HeroSX / 100, 31, color::BLACK, true));

            shapes.push_back(object2d::CreateRectangle(
                "Queen_mouth",
                glm::vec2(HeroSX * 47 / 100, HeroSX * 525 / 1000),
                HeroSX * 6 / 100, HeroSX / 100, color::RED, true));

            // Dress decoration
            shapes.push_back(object2d::CreateHeart(
                "Queen_heart",
                glm::vec2(HeroSX / 2, HeroSX * 22 / 100),
                HeroSX / 10, 64, color::PINK, true));

            shapes.push_back(object2d::CreateRectangle(
                "Queen_belt",
                glm::vec2(HeroSX * 41 / 100, HeroSX * 31 / 100),
                HeroSX * 18 / 100, HeroSX * 25 / 1000, color::YELLOW, true));

            // Scepter
            shapes.push_back(object2d::CreateCircle(
                "Queen_orb",
                glm::vec2(HeroSX * 77 / 100, HeroSX * 60 / 100),
                HeroSX / 25, 31, color::YELLOW, true));

            shapes.push_back(object2d::CreateRectangle(
                "Queen_staff",
                glm::vec2(HeroSX * 76 / 100, HeroSX * 8 / 100),
                HeroSX * 2 / 100, HeroSX / 2, color::ORANGE, true));

            // Head and dress
            shapes.push_back(object2d::CreateCircle(
                "Queen_head",
                glm::vec2(HeroSX / 2, HeroSX * 57 / 100),
                HeroSX * 9 / 100, 31, color::SNOW, true));

            shapes.push_back(object2d::CreateTriangle(
                "Queen_dress",
                { glm::vec2(HeroSX * 28 / 100, HeroSX * 8 / 100),
                  glm::vec2(HeroSX * 72 / 100, HeroSX * 8 / 100),
                  glm::vec2(HeroSX / 2,        HeroSX / 2) },
                color::RED, true));
                break;

        case HeroID::Mage:
            color_fill = color::PURPLE;

            // Hat
            shapes.push_back(object2d::CreateRectangle(
                "Mage_hat_band",
                glm::vec2(HeroSX * 39 / 100, HeroSX * 47 / 100),
                HeroSX * 22 / 100, HeroSX * 2 / 100, color::YELLOW, true));

            shapes.push_back(object2d::CreateTriangle(
                "Mage_hat",
                { glm::vec2(HeroSX * 39 / 100, HeroSX * 47 / 100),
                  glm::vec2(HeroSX * 61 / 100, HeroSX * 47 / 100),
                  glm::vec2(HeroSX / 2,        HeroSX * 62 / 100) },
                color::BLUE, true));

            shapes.push_back(object2d::CreateRectangle(
                "Mage_brim",
                glm::vec2(HeroSX * 35 / 100, HeroSX * 455 / 1000),
                HeroSX * 30 / 100, HeroSX * 25 / 1000, color::BLUE, true));

            // Face
            shapes.push_back(object2d::CreateCircle(
                "Mage_eye_l",
                glm::vec2(HeroSX * 465 / 1000, HeroSX * 41 / 100),
                HeroSX / 100, 31, color::BLACK, true));

            shapes.push_back(object2d::CreateCircle(
                "Mage_eye_r",
                glm::vec2(HeroSX * 535 / 1000, HeroSX * 41 / 100),
                HeroSX / 100, 31, color::BLACK, true));

            shapes.push_back(object2d::CreateTriangle(
                "Mage_beard",
                { glm::vec2(HeroSX * 44 / 100, HeroSX * 375 / 1000),
                  glm::vec2(HeroSX * 56 / 100, HeroSX * 375 / 1000),
                  glm::vec2(HeroSX / 2,        HeroSX * 25 / 100) },
                color::GRAY_LIGHT, true));

            // Stars on the robe
            shapes.push_back(object2d::CreateCircle(
                "Mage_star1",
                glm::vec2(HeroSX * 45 / 100, HeroSX * 12 / 100),
                HeroSX / 100, 31, color::YELLOW, true));

            shapes.push_back(object2d::CreateCircle(
                "Mage_star2",
                glm::vec2(HeroSX * 56 / 100, HeroSX / 5),
                HeroSX / 100, 31, color::YELLOW, true));

            shapes.push_back(object2d::CreateCircle(
                "Mage_star3",
                glm::vec2(HeroSX / 2, HeroSX * 8 / 100),
                HeroSX / 100, 31, color::YELLOW, true));

            // Staff
            shapes.push_back(object2d::CreateCircle(
                "Mage_orb_core",
                glm::vec2(HeroSX * 77 / 100, HeroSX * 56 / 100),
                HeroSX * 18 / 1000, 31, color::WHITE, true));

            shapes.push_back(object2d::CreateCircle(
                "Mage_orb",
                glm::vec2(HeroSX * 77 / 100, HeroSX * 56 / 100),
                HeroSX * 4 / 100, 31, color::YELLOW, true));

            shapes.push_back(object2d::CreateRectangle(
                "Mage_staff",
                glm::vec2(HeroSX * 76 / 100, HeroSX * 4 / 100),
                HeroSX * 2 / 100, HeroSX / 2, color::ORANGE, true));

            // Head and robe
            shapes.push_back(object2d::CreateCircle(
                "Mage_head",
                glm::vec2(HeroSX / 2, HeroSX * 40 / 100),
                HeroSX * 7 / 100, 31, color::SNOW, true));

            shapes.push_back(object2d::CreateTriangle(
                "Mage_robe",
                { glm::vec2(HeroSX * 30 / 100, HeroSX * 4 / 100),
                  glm::vec2(HeroSX * 70 / 100, HeroSX * 4 / 100),
                  glm::vec2(HeroSX / 2,        HeroSX * 38 / 100) },
                color::BLUE, true));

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
