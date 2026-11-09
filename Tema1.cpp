#include "Tema1.h"

Tema1::Tema1() {
    gameplay_handler = new GameplayHandler();
    render_handler = new RenderHandler();
    collision_handler = new CollisionHandler();
}

Tema1::~Tema1() {
    delete gameplay_handler;
    delete render_handler;
    delete collision_handler;
}

void Tema1::Init() {
    glLineWidth(LINE_WIDTH);

    // Camera implementation took from camera.h
    // Forum said it's ok for this homework
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 100));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    gameplay_handler->assign_pile_to_players(resolution);

    render_handler->get_players(gameplay_handler->get_player1(), gameplay_handler->get_player2());

    // Load all meshes that the game needs
    render_handler->load_meshes(resolution, LINE_WIDTH);

    collision_handler->update_card_size(render_handler->get_card_size());

    gameplay_handler->deal_starting_cards();
}

void Tema1::FrameStart() {
    // Clear screen
    glClearColor(0.239f, 0.169f, 0.122f, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Set viewport
    glm::ivec2 resolution = window->GetResolution();
    glViewport(0, 0, resolution.x, resolution.y);
}

void Tema1::Update(float deltaTimeSeconds) {
    gameplay_handler->update(deltaTimeSeconds);

    // Render everything there is to render
    render_handler->build_draw_list(items);
    for (auto item : items) {
        render_shape(item.shape, item.matrix, DEFAULT_SHADER);
    }

    bool timeup = gameplay_handler->add_time(deltaTimeSeconds);
    render_handler->update_turn_timer((GameplayHandler::TURN_DURATION - gameplay_handler->get_time()) / GameplayHandler::TURN_DURATION);

    if (timeup) {
        gameplay_handler->advance_turn();
    }
}

void Tema1::FrameEnd() {

}

void Tema1::OnInputUpdate(float deltaTime, int mods) {

}

void Tema1::OnKeyPress(int key, int mods) {

}

void Tema1::OnKeyRelease(int key, int mods) {

}

void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {
    collision_handler->update_mouse_position(mouseX, window->GetResolution().y - mouseY);
    render_handler->update_mouse_position(mouseX, window->GetResolution().y - mouseY);

    int card_index = collision_handler->get_card_from_hand(gameplay_handler->get_player1()->get_hand());
    render_handler->assign_index_card(card_index);
}

void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {
    // Testing taking cards
    // gameplay_handler->get_player1()->take_new_card();
    if (button == 1 && gameplay_handler->is_player1_turn()) {
        render_handler->assign_state_card(true);

        if (collision2d::point_rectangle(mouseX, window->GetResolution().y - mouseY, render_handler->get_draw1_rect())) {
            gameplay_handler->get_player1()->take_new_card();
        }

        if (collision2d::point_rectangle(mouseX, window->GetResolution().y - mouseY, render_handler->get_turn_button_rect())) {
            gameplay_handler->advance_turn();
        }

        int ally_index = collision_handler->get_unit_from_field(gameplay_handler->get_player1()->get_field()->get_units());
        int enemy_index = collision_handler->get_unit_from_field(gameplay_handler->get_player2()->get_field()->get_units());

        // Selected enemy unit
        render_handler->assign_enemy_unit(enemy_index);
        if (enemy_index != -1) {
            if (render_handler->get_ally_index() != -1) {

            }
        }

        // Selected ally unit
        render_handler->assign_ally_unit(ally_index);
        if (ally_index != -1) {
            render_handler->assign_ally_ready(gameplay_handler->get_player1()->get_field()->get_units()[ally_index]->can_be_used());
            if (render_handler->get_enemy_index() != -1) {

            }
        }
    }
}

void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {
    if (button == 1 && gameplay_handler->is_player1_turn()) {
        render_handler->assign_state_card(false);

        // Remove the card from the hand and put it in the field
        if (render_handler->get_index_card() != -1) {
            if (collision2d::point_rectangle(mouseX, window->GetResolution().y - mouseY, render_handler->get_field_rect())) {
                gameplay_handler->get_player1()->add_to_field(render_handler->get_index_card());
            }
        }

        int card_index = collision_handler->get_card_from_hand(gameplay_handler->get_player1()->get_hand());
        render_handler->assign_index_card(card_index);
    }
}

void Tema1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) {

}

void Tema1::OnWindowResize(int width, int height) {

}

// Wrap over RenderMesh2D to support custom Color and ComplexShape implemenetations
void Tema1::render_shape(Mesh *mesh, const glm::mat3 &modelMatrix, Shader *shader) {
    RenderMesh2D(mesh, shader, modelMatrix);
}

void Tema1::render_shape(Mesh *mesh, const glm::mat3 &modelMatrix, const color::Color &color) {
    RenderMesh2D(mesh, modelMatrix, color.to_vec3());
}

void Tema1::render_shape(ComplexShape *shape, const glm::mat3 &modelMatrix, Shader *shader) {
    glm::mat3 group = modelMatrix * shape->group_matrix();

    for (auto &part : shape->get_parts()) {
        render_shape(part.mesh, group * part.local, shader);
    }
}

void Tema1::render_shape(ComplexShape *shape, const glm::mat3 &modelMatrix, const color::Color &color) {
    glm::mat3 group = modelMatrix * shape->group_matrix();

    for (auto &part : shape->get_parts()) {
        render_shape(part.mesh, group * part.local, color);
    }
}
