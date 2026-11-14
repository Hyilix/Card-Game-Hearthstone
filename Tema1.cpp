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

    auto player1 = gameplay_handler->get_player1();
    auto player2 = gameplay_handler->get_player2();

    render_handler->get_players(player1, player2);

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
    // The game has ended. Wait a few seconds while displaying the winner side, then quit game
    // But wait for all animations to finish
    if (game_ended && !TweenSystem::instance().busy()) {
        end_timer -= deltaTimeSeconds;

        if (end_timer <= 0) {
            window->Close();
        }

        render_handler->build_draw_list(items, deltaTimeSeconds, gameplay_handler->is_player1_turn());

        // Sort the items based on their layer
        std::sort(items.begin(), items.end(),
                [](const RenderHandler::RenderItem &a, const RenderHandler::RenderItem &b) { return a.layer < b.layer; });

        for (auto item : items) {
            render_shape(item.shape, item.matrix, DEFAULT_SHADER);
        }

        return;
    }
    // Render everything there is to render
    render_handler->build_draw_list(items, deltaTimeSeconds, gameplay_handler->is_player1_turn());
    if (aiming) {
        render_handler->add_arrow_to_render(items, aim_from, cursor);
    }
    // Sort the items based on their layer
    std::sort(items.begin(), items.end(),
            [](const RenderHandler::RenderItem &a, const RenderHandler::RenderItem &b) { return a.layer < b.layer; });

    for (auto item : items) {
        render_shape(item.shape, item.matrix, DEFAULT_SHADER);
    }

    // Don't update the timer during animations
    if (!TweenSystem::instance().busy()) {
        bool timeup = gameplay_handler->add_time(deltaTimeSeconds);
        render_handler->update_turn_timer((GameplayHandler::TURN_DURATION - gameplay_handler->get_time()) / GameplayHandler::TURN_DURATION);

        if (timeup) {
            gameplay_handler->advance_turn();

            render_handler->assign_state_card(false);

            if (!gameplay_handler->is_player1_turn()) {
                aiming = false;
                render_handler->assign_aiming(false);
                render_handler->assign_aiming_from(-1);
            }
            if (gameplay_handler->is_player1_turn()) {
                int card_index = collision_handler->get_card_from_hand(gameplay_handler->get_player1()->get_hand());
                render_handler->assign_index_card(card_index);
            }
        }
    }

    // Let the AI have fun
    if (gameplay_handler->is_player2_turn()) {
        gameplay_handler->update_ai(deltaTimeSeconds);
    }

    // Has a hero died?
    if (gameplay_handler->get_player1()->get_hero()->is_dead()) {
        game_ended = true;
        render_handler->set_player1_lost();
    } else if (gameplay_handler->get_player2()->get_hero()->is_dead()) {
        game_ended = true;
        render_handler->set_player2_lost();
    }

    if (!TweenSystem::instance().busy()) {
        gameplay_handler->get_player1()->check_dead_units();
        gameplay_handler->get_player2()->check_dead_units();
    }

    TweenSystem::instance().update(deltaTimeSeconds);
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
    auto player1 = gameplay_handler->get_player1();
    auto player2 = gameplay_handler->get_player2();

    cursor = glm::vec2(mouseX, window->GetResolution().y - mouseY);

    collision_handler->update_mouse_position(cursor.x, cursor.y);
    render_handler->update_mouse_position(cursor.x, cursor.y);

    if (gameplay_handler->is_player1_turn()) {
        int card_index = collision_handler->get_card_from_hand(player1->get_hand());
        render_handler->assign_index_card(card_index);

        int ally_index = collision_handler->get_unit_from_field(player1->get_field()->get_units());
        int enemy_index = collision_handler->get_unit_from_field(player2->get_field()->get_units());

        render_handler->assign_ally_hov_unit(ally_index);
        render_handler->assign_enemy_hov_unit(enemy_index);
    }
}

void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {
    auto player1 = gameplay_handler->get_player1();
    auto player2 = gameplay_handler->get_player2();

    if (button == 1 && gameplay_handler->is_player1_turn() && !TweenSystem::instance().busy()) {
        render_handler->assign_state_card(true);

        if (collision2d::point_rectangle(cursor.x, cursor.y, render_handler->get_draw1_rect())) {
            player1->take_new_card();
        }

        if (collision2d::point_rectangle(cursor.x, cursor.y, render_handler->get_turn_button_rect())) {
            gameplay_handler->advance_turn();
            render_handler->assign_state_card(false);
        }

        bool pressed_hero1 = collision2d::point_rectangle(cursor.x, cursor.y, render_handler->get_hero1());
        bool pressed_hero2 = collision2d::point_rectangle(cursor.x, cursor.y, render_handler->get_hero2());

        // Damage the enemy hero
        if (pressed_hero2 && render_handler->get_ally_index() != -1) {
            auto unit = player1->get_field()->get_units()[render_handler->get_ally_index()];

            // if (unit->can_be_used()) {
            //     player2->get_hero()->take_damage(unit->get_damage());
            //     unit->activate(false);
            // }
            bool combat_result = player1->combat(player2, unit, player2->get_hero());
        }

        int ally_index = collision_handler->get_unit_from_field(player1->get_field()->get_units());
        int enemy_index = collision_handler->get_unit_from_field(player2->get_field()->get_units());

        // Selected enemy unit
        render_handler->assign_enemy_unit(enemy_index);
        if (enemy_index != -1) {
            // Check if there is a selected ally unit to attack with
            if (render_handler->get_ally_index() != -1) {
                auto unit = player1->get_field()->get_units()[render_handler->get_ally_index()];
                auto enemy = player2->get_field()->get_units()[render_handler->get_enemy_index()];

                // Clash between cards (player side)
                bool combat_result = player1->combat(player2, unit, enemy);
            }
        }

        // Selected ally unit
        render_handler->assign_ally_unit(ally_index);
        if (ally_index != -1) {
            Unit *selected_unit = player1->get_field()->get_units()[ally_index];
            render_handler->assign_ally_ready(selected_unit->can_be_used());

            if (selected_unit->can_be_used()) {
                aiming = true;
                render_handler->assign_aiming(true);

                auto card_size = render_handler->get_card_size();
                aim_from = selected_unit->get_shape()->get_corner() + glm::vec2(card_size.x / 2, card_size.y / 2);

                render_handler->assign_aiming_from(ally_index);
            }
        } else {
            aiming = false;
            render_handler->assign_aiming(false);
            render_handler->assign_aiming_from(-1);
        }
    } else {
        aiming = false;
        render_handler->assign_aiming(false);
        render_handler->assign_aiming_from(-1);
    }
}

void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {
    auto player1 = gameplay_handler->get_player1();
    auto player2 = gameplay_handler->get_player2();

    if (button == 1 && gameplay_handler->is_player1_turn()) {
        render_handler->assign_state_card(false);

        // Remove the card from the hand and put it in the field
        if (render_handler->get_index_card() != -1) {
            if (collision2d::point_rectangle(cursor.x, cursor.y, render_handler->get_field_rect())) {
                player1->add_to_field(render_handler->get_index_card());
            }
        }

        int card_index = collision_handler->get_card_from_hand(player1->get_hand());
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
        if (part.flash) {
            render_shape(part.mesh, group * part.local, part.flash_color);
        } else {
            render_shape(part.mesh, group * part.local, shader);
        }
    }
}

void Tema1::render_shape(ComplexShape *shape, const glm::mat3 &modelMatrix, const color::Color &color) {
    glm::mat3 group = modelMatrix * shape->group_matrix();

    for (auto &part : shape->get_parts()) {
        render_shape(part.mesh, group * part.local, color);
    }
}
