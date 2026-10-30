#include "RenderHandler.h"
#include "object2d/complex_shape/ComplexShape.h"
#include "object2d/object2d.h"

RenderHandler::RenderHandler() {
    surface = new Surface();
    background = new ComplexShape();
}

RenderHandler::~RenderHandler() {
    delete surface;
    delete background;
}

std::vector<Mesh *> RenderHandler::load_meshes(glm::ivec2 resolution, float line_width, Player *player1, Player *player2) {
    // TODO: Add surface an UI support
    // TODO: Move the rendering logic away from Field and put it in RenderHandler in a "background" ComplexShape

    std::vector<Mesh *> meshes;

    float fieldSX = (float)resolution.x / 1.75f;
    float fieldSY = (float)resolution.y / 4.0f;

    // Initialize background
    Mesh *field1 = object2d::CreateRectangle(
            "field1", glm::vec2(0, 0),
            fieldSX, fieldSY,
            {
                color::Color(134, 63, 2),
                color::Color(134, 63, 2),
                color::Color(134, 63, 2),
                color::Color(134, 63, 2),
            },
            true);

    Mesh *outline1 = object2d::CreateRectangle(
            "outline_red", glm::vec2(0, 0),
            fieldSX, fieldSY,
            color::Color(200, 200, 200), false);

    Mesh *field2 = object2d::CreateRectangle(
            "field1", glm::vec2(0, fieldSY + line_width / 2),
            fieldSX, fieldSY,
            {
                color::Color(134, 63, 2),
                color::Color(134, 63, 2),
                color::Color(134, 63, 2),
                color::Color(134, 63, 2),
            },
            true);

    Mesh *outline2 = object2d::CreateRectangle(
            "outline_blue", glm::vec2(0, fieldSY + line_width / 2),
            fieldSX, fieldSY,
            color::Color(200, 200, 200), false);

    background->add_mesh(field1);
    background->add_mesh(field2);
    background->add_mesh(outline1);
    background->add_mesh(outline2);

    background->move_by(glm::vec2((float)resolution.x / 2 - fieldSX / 2, (float)resolution.y / 2 - (fieldSY + 4 * line_width)));

    // Add the meshes to be loaded
    meshes.push_back(field1);
    meshes.push_back(field2);
    meshes.push_back(outline1);
    meshes.push_back(outline2);

    return meshes;
}

void RenderHandler::update(float deltaTimeSeconds) {

}

ComplexShape *RenderHandler::get_background() {
    return background;
}
