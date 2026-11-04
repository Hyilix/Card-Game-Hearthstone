#include "RenderHandler.h"
#include "cards/CardShapes.h"
#include "transform2D.h"
#include <ostream>
#include <system_error>

RenderHandler::RenderHandler() {
    surface = new Surface();
    background = new ComplexShape();
}

RenderHandler::~RenderHandler() {
    delete surface;
    delete background;
}

// TODO: Add surface an UI support
void RenderHandler::load_meshes(glm::ivec2 resolution, float line_width) {
    std::vector<Mesh *> meshes;

    this->resolution = resolution;
    this->line_width = line_width;

    fieldSX = (float)resolution.x / 1.75f;
    fieldSY = (float)resolution.y / 4.0f;

    // Initialize background
    Mesh *field1 = object2d::CreateRectangle(
            "field1", glm::vec2(0, 0),
            fieldSX, fieldSY,
            color::TALBE_BACKGROUND,
            true);
    background->add_mesh(field1);

    Mesh *outline1 = object2d::CreateRectangle(
            "outline1", glm::vec2(0, 0),
            fieldSX, fieldSY,
            color::TABLE_OUTLINE,
            false);
    background->add_mesh(outline1);

    Mesh *field2 = object2d::CreateRectangle(
            "field2", glm::vec2(0, fieldSY + line_width / 2),
            fieldSX, fieldSY,
            color::TALBE_BACKGROUND,
            true);
    background->add_mesh(field2);

    Mesh *outline2 = object2d::CreateRectangle(
            "outline2", glm::vec2(0, fieldSY + line_width / 2),
            fieldSX, fieldSY,
            color::TABLE_OUTLINE,
            false);
    background->add_mesh(outline2);

    // Mesh *test = object2d::CreateSword(
    //         "test", glm::vec2(-100, -100),
    //         200.0f, 45.0f,
    //         color::RED,
    //         true);
    // background->add_mesh(test);

    background->move_by(glm::vec2((float)resolution.x / 2 - fieldSX / 2, (float)resolution.y / 2 - (fieldSY + 4 * line_width)));

    // Build Card Back Texture
    BackShape = card_shapes::build_back(resolution);
}

void RenderHandler::update(float deltaTimeSeconds) {

}

void RenderHandler::get_players(Player *player1, Player *player2) {
    this->player1 = player1;
    this->player2 = player2;
}

void RenderHandler::build_draw_list(std::vector<RenderItem> &items) {
    // Clear the items before adding shapes
    items.clear();

    // Render the background last
    items.push_back({ background, (int)(1 << 16) });

    // Player 1
    // Draw 1, 2 or 3 cards where the pile is
    size_t plr1_pile_size = player1->get_pile().size();
    for (int i = 0; i < 3; i++) {
        if (plr1_pile_size >= 1 + i) {
            items.push_back({
                BackShape,
                10 + i,
                transform2d::Translate(
                    (float)resolution.x / 2 - fieldSX / 2 - (float)resolution.x * card_shapes::SX_RATIO * (1.5 + 0.2 * i),
                    (float)resolution.y / 2 - (fieldSY + 4 * line_width) + (float)resolution.y * card_shapes::SY_RATIO / 8
                )
            });
        }
    }

    // Draw player hand
    size_t i = 0;
    auto hand1 = player1->get_hand();
    auto size1 = hand1.size();
    for (Card *c : hand1) {
        float total = size1 * (float)resolution.x * card_shapes::SX_RATIO + (size1 - 1) * GAP;
        float x = ((float)resolution.x - total) / 2 + i * ((float)resolution.x * card_shapes::SX_RATIO + GAP);
        float y = ((float)resolution.y / 2 - (fieldSY + 4 * line_width)) / 2 - (float)resolution.y * card_shapes::SY_RATIO / 2;

        c->get_shape()->move_at(glm::vec2(x, y));

        items.push_back({ c->get_shape(), 10 });

        i++;
    }

    // Player 2
    // Draw 1, 2 or 3 cards where the pile is
    size_t plr2_pile_size = player2->get_pile().size();
    for (int i = 0; i < 3; i++) {
        if (plr2_pile_size >= 1 + i) {
            items.push_back({
                BackShape,
                10 + i,
                transform2d::Translate(
                    (float)resolution.x / 2 - fieldSX / 2 - (float)resolution.x * card_shapes::SX_RATIO * (1.5 + 0.2 * i),
                    (float)resolution.y / 2 + (float)resolution.y * card_shapes::SY_RATIO / 8
                )
            });
        }
    }

    // Draw player hand
    i = 0;
    auto hand2 = player2->get_hand();
    auto size2 = hand2.size();
    for (Card *c : hand2) {
        float total = size2 * (float)resolution.x * card_shapes::SX_RATIO + (size2 - 1) * GAP;
        float x = ((float)resolution.x - total) / 2 + i * ((float)resolution.x * card_shapes::SX_RATIO + GAP);
        float y = ((float)resolution.y / 2 + fieldSY) + ((float)resolution.y / 2 - fieldSY) / 2 - (float)resolution.y * card_shapes::SY_RATIO / 2;

        // c->get_shape()->move_at(glm::vec2(x, y));

        items.push_back({ BackShape, 10, transform2d::Translate(x, y) });

        i++;
    }

    // Sort the items based on their layer
    std::sort(items.begin(), items.end(),
            [](const RenderItem &a, const RenderItem &b) { return a.layer < b.layer; });
}
