#include "RenderHandler.h"

RenderHandler::RenderHandler() {
    surface = new Surface();
}

RenderHandler::~RenderHandler() {
    delete surface;
}

std::vector<Mesh *> RenderHandler::load_meshes(glm::ivec2 resolution, Player *player1, Player *player2) {
    // TODO: Add surface an UI support
    // TODO: Move the rendering logic away from Field and put it in RenderHandler in a "background" ComplexShape

    std::vector<Mesh *> meshes;

    meshes.push_back(player1->get_field()->create_shape("field1", (float)resolution.x / 2, (float)resolution.y / 2));

    return meshes;
}

void RenderHandler::update(float deltaTimeSeconds) {

}
