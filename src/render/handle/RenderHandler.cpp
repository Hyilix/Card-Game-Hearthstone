#include "RenderHandler.h"
#include "render/color/Color.h"

RenderHandler::RenderHandler() {
    surface = new Surface();
    background = new ComplexShape();
}

RenderHandler::~RenderHandler() {
    delete surface;
    delete background;
}

// TODO: Add surface an UI support
void RenderHandler::load_meshes(glm::ivec2 resolution, float line_width, Player *player1, Player *player2) {
    std::vector<Mesh *> meshes;

    float fieldSX = (float)resolution.x / 1.75f;
    float fieldSY = (float)resolution.y / 4.0f;

    // Initialize background
    Mesh *field1 = object2d::CreateRectangle(
            "field1", glm::vec2(0, 0),
            fieldSX, fieldSY,
            color::TALBE_BACKGROUND,
            true);
    background->add_mesh(field1);

    Mesh *outline1 = object2d::CreateRectangle(
            "outline_red", glm::vec2(0, 0),
            fieldSX, fieldSY,
            color::TABLE_OUTLINE,
            false);
    background->add_mesh(outline1);

    Mesh *field2 = object2d::CreateRectangle(
            "field1", glm::vec2(0, fieldSY + line_width / 2),
            fieldSX, fieldSY,
            color::TALBE_BACKGROUND,
            true);
    background->add_mesh(field2);

    Mesh *outline2 = object2d::CreateRectangle(
            "outline_blue", glm::vec2(0, fieldSY + line_width / 2),
            fieldSX, fieldSY,
            color::TABLE_OUTLINE,
            false);
    background->add_mesh(outline2);

    background->move_by(glm::vec2((float)resolution.x / 2 - fieldSX / 2, (float)resolution.y / 2 - (fieldSY + 4 * line_width)));

    TestCard = new Card(CardID::Test);
    // TestShape = card_shapes::build(resolution, CardID::Test);
    TestShape = card_shapes::build_back(resolution);

    TestShape->move_by(background->get_corner() + glm::vec2(fieldSX / 128, 8-background->get_corner().y));
}

void RenderHandler::update(float deltaTimeSeconds) {

}

ComplexShape *RenderHandler::get_background() {
    return background;
}
