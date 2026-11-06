#include "RenderHandler.h"
#include "transform2D.h"

RenderHandler::RenderHandler() {
    surface = new Surface();
    background = new ComplexShape();

    Heart = new ComplexShape();
    Attack = new ComplexShape();
    Mana = new ComplexShape();

    Heart_shape = new ComplexShape();
    Attack_shape = new ComplexShape();
}

RenderHandler::~RenderHandler() {
    delete surface;
    delete background;

    delete Heart;
    delete Attack;
    delete Mana;

    delete Heart_shape;
    delete Attack_shape;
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

    // Initialize icons
    // Sword
    Mesh *attack_shape = object2d::CreateSword(
            "Attack_icon_shape", glm::vec2(sword_size / 3, 0),
            sword_size, 45.0f,
            color::BLACK,
            true);
    Attack_shape->add_mesh(attack_shape);

    Mesh *attack_outline = object2d::CreateSword(
            "Attack_icon_outline", glm::vec2(sword_size / 3, 0),
            sword_size, 45.0f,
            color::BLACK,
            false);
    Attack->add_mesh(attack_outline);

    Mesh *attack_background = object2d::CreateSword(
            "Attack_icon_background", glm::vec2(sword_size / 3, 0),
            sword_size, 45.0f,
            color::YELLOW,
            true);
    Attack->add_mesh(attack_background);

    // Hearts
    Mesh *heart_shape = object2d::CreateHeart(
            "Heart_icon_outline", glm::vec2(-heart_size / 3, 0),
            heart_size, 30,
            color::BLACK,
            true);
    Heart_shape->add_mesh(heart_shape);

    Mesh *heart_outline = object2d::CreateHeart(
            "Heart_icon_outline", glm::vec2(-heart_size / 3, 0),
            heart_size, 30,
            color::BLACK,
            false);
    Heart->add_mesh(heart_outline);

    Mesh *heart_background = object2d::CreateHeart(
            "Heart_icon_background", glm::vec2(-heart_size / 3, 0),
            heart_size, 30,
            color::RED,
            true);
    Heart->add_mesh(heart_background);

    // Mana
    Mesh *mana_outline = object2d::CreateHexagon(
            "Mana_icon_outline", glm::vec2(mana_size / 3, 0),
            mana_size,
            color::BLACK,
            false);
    Mana->add_mesh(mana_outline);

    Mesh *mana_background = object2d::CreateHexagon(
            "Mana_icon_background", glm::vec2(mana_size / 3, 0),
            mana_size,
            color::BLUE,
            true);
    Mana->add_mesh(mana_background);

    background->move_by(glm::vec2((float)resolution.x / 2 - fieldSX / 2, (float)resolution.y / 2 - (fieldSY + 4 * line_width)));

    // Build Card Back Texture
    BackShape = card_shapes::build_back(resolution);
}

void RenderHandler::update(float deltaTimeSeconds) {

}

glm::vec2 RenderHandler::get_card_size() {
    return glm::vec2((float)resolution.x * card_shapes::SX_RATIO, (float)resolution.y * card_shapes::SY_RATIO);
}

collision2d::Rectangle RenderHandler::get_field_rect() {
    return collision2d::Rectangle(
            (float)resolution.x / 2 - fieldSX / 2,
            (float)resolution.y / 2 - (fieldSY + 4 * line_width),
            fieldSX,
            fieldSY * 2 + 4 * line_width
        );
}

int RenderHandler::get_index_card() {
    return selected_card;
}

void RenderHandler::assign_selected_card(int index, bool selected) {
    selected_card = index;
    is_selected = selected;
}

void RenderHandler::assign_index_card(int index) {
    if (!is_selected) {
        selected_card = index;
    }
}

void RenderHandler::assign_state_card(bool selected) {
    is_selected = selected;
}

void RenderHandler::update_mouse_position(int x, int y) {
    mouse_x = x;
    mouse_y = y;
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

    float CardSX = (float)resolution.x * card_shapes::SX_RATIO;
    float CardSY = (float)resolution.y * card_shapes::SY_RATIO;

    for (Card *c : hand1) {
        float total = size1 * CardSX + (size1 - 1) * GAP;
        float x = ((float)resolution.x - total) / 2 + i * (CardSX + GAP);
        float y = ((float)resolution.y / 2 - (fieldSY + 4 * line_width)) / 2 - CardSY / 2;

        c->get_shape()->move_at(glm::vec2(x, y));

        int layer_change = 0;

        if (i == selected_card) {
            layer_change = -900;
            if (is_selected == false) {
                c->get_shape()->scale_at(glm::vec2(hover_scale_factor, hover_scale_factor));
                c->get_shape()->move_by(glm::vec2(CardSX * (1 - hover_scale_factor) / 2, CardSY * (1 - hover_scale_factor) / 2));
            } else {
                c->get_shape()->scale_at(glm::vec2(selected_scale_factor, selected_scale_factor));
                c->get_shape()->move_at(glm::vec2(mouse_x - CardSX * selected_scale_factor / 2, mouse_y - CardSY * selected_scale_factor / 2));
            }
        } else {
            c->get_shape()->scale_at(glm::vec2(1, 1));
        }

        items.push_back({ c->get_shape(), 50 + layer_change});

        // Draw mana cost
        glm::mat3 card_m = c->get_shape()->group_matrix();

        int mana = c->get_def()->mana_cost;
        int overlap_mana = 4;
        for (int j = 0; j < mana; j++) {
            int x_add = j % overlap_mana * 2 * mana_size;
            int y_add = (j / overlap_mana) * 2 * mana_size;

            glm::mat3 trans = card_m * transform2d::Translate(x_add, CardSY - y_add);
            items.push_back({ Mana, 9 + j + layer_change, trans });
        }

        // Draw health points
        int hp = c->get_def()->stats.hp;
        int overlap_hp = 5;
        for (int i = 0; i < hp; i++) {
            int y_add = i % overlap_hp * heart_size;
            int x_add = (i / overlap_hp) * heart_size;

            glm::mat3 trans = card_m * transform2d::Translate(CardSX - x_add, y_add);
            items.push_back({ Heart, 9 + i + layer_change, trans });
        }

        // Draw attack points
        int attack = c->get_def()->stats.damage;
        int overlap_attack = 7;
        for (int i = 0; i < attack; i++) {
            int y_add = i % overlap_attack * sword_size / 2;
            int x_add = (i / overlap_attack) * sword_size / 1.5;

            glm::mat3 trans = card_m * transform2d::Translate(x_add, y_add);
            items.push_back({ Attack, 9 + i + layer_change, trans });
        }

        i++;
    }

    // Draw player field
    i = 0;
    auto field1 = player1->get_field()->get_cards();
    auto size_f1 = field1.size();
    for (Card *c : field1) {
        float total = size_f1 * CardSX + (size_f1 - 1) * GAP;
        float x = ((float)resolution.x - total) / 2 + i * (CardSX + GAP);
        float y = ((float)resolution.y / 2 + fieldSY) / 2 - CardSY / 2;

        c->get_shape()->move_at(glm::vec2(x, y));
        c->get_shape()->scale_at(glm::vec2(1, 1));

        items.push_back({ c->get_shape(), 50});

        // Draw health points
        int hp = c->get_def()->stats.hp;
        int overlap_hp = 5;
        for (int i = 0; i < hp; i++) {
            int y_add = i % overlap_hp * heart_size;
            int x_add = (i / overlap_hp) * heart_size;
            items.push_back({ Heart, 9 + i, transform2d::Translate(x + CardSX - x_add, y + y_add) });
        }

        // Draw attack points
        int attack = c->get_def()->stats.damage;
        int overlap_attack = 7;
        for (int i = 0; i < attack; i++) {
            int y_add = i % overlap_attack * sword_size / 2;
            int x_add = (i / overlap_attack) * sword_size / 1.5;
            items.push_back({ Attack, 9 + i, transform2d::Translate(x + x_add, y + y_add) });
        }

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
