#include "RenderHandler.h"
#include "cards/CardShapes.h"
#include "object2d/complex_shape/ComplexShape.h"
#include "object2d/object2d.h"
#include "transform2D.h"
#include "utils/math_utils.h"

RenderHandler::RenderHandler() {
    surface = new Surface();
    background = new ComplexShape();
    turn_button = new ComplexShape();
    turn_timer = new ComplexShape();
    silence_icon = new ComplexShape();

    highlight = new ComplexShape();
    highlight_hero = new ComplexShape();
    highlight_table = new ComplexShape();

    Heart = new ComplexShape();
    Attack = new ComplexShape();
    Mana = new ComplexShape();
    Shield = new ComplexShape();

    Heart_shape = new ComplexShape();
    Attack_shape = new ComplexShape();
    Mana_shape = new ComplexShape();

    arrow_head = new ComplexShape();
    arrow_shaft = new ComplexShape();
}

RenderHandler::~RenderHandler() {
    delete surface;
    delete background;
    delete turn_button;
    delete turn_timer;
    delete silence_icon;

    delete highlight;
    delete highlight_hero;
    delete highlight_table;

    delete Heart;
    delete Attack;
    delete Mana;
    delete Shield;

    delete Heart_shape;
    delete Attack_shape;
    delete Mana_shape;

    delete arrow_head;
    delete arrow_shaft;
}

void RenderHandler::load_meshes(glm::ivec2 resolution, float line_width) {
    std::vector<Mesh *> meshes;

    this->aspect_ratio = (float)resolution.x / base_res_x;

    this->resolution = resolution;
    this->line_width = line_width;

    fieldSX = (float)resolution.x / 1.75f;
    fieldSY = (float)resolution.y / 4.0f;

    const float CardSX = (float)resolution.x * card_shapes::SX_RATIO;
    const float CardSY = (float)resolution.y * card_shapes::SY_RATIO;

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

    Mesh *hand_zones = object2d::CreateRectangle(
            "hand_zones", glm::vec2(0, -(float)resolution.y),
            fieldSX, (float)resolution.y * 2,
            color::HARDWOOD,
            true);
    background->add_mesh(hand_zones);

    // Initialize icons
    // Sword
    Mesh *attack_shape = object2d::CreateSword(
            "Attack_icon_shape", glm::vec2(sword_size / 3, 0),
            sword_size * aspect_ratio, 45.0f,
            color::BLACK,
            true);
    Attack_shape->add_mesh(attack_shape);

    Mesh *attack_outline = object2d::CreateSword(
            "Attack_icon_outline", glm::vec2(sword_size / 3, 0),
            sword_size * aspect_ratio, 45.0f,
            color::BLACK,
            false);
    Attack->add_mesh(attack_outline);

    Mesh *attack_background = object2d::CreateSword(
            "Attack_icon_background", glm::vec2(sword_size / 3, 0),
            sword_size * aspect_ratio, 45.0f,
            color::YELLOW,
            true);
    Attack->add_mesh(attack_background);

    // Hearts
    Mesh *heart_shape = object2d::CreateHeart(
            "Heart_icon_outline", glm::vec2(-heart_size / 3, 0),
            heart_size * aspect_ratio, 30,
            color::BLACK,
            true);
    Heart_shape->add_mesh(heart_shape);

    Mesh *heart_outline = object2d::CreateHeart(
            "Heart_icon_outline", glm::vec2(-heart_size / 3, 0),
            heart_size * aspect_ratio, 30,
            color::BLACK,
            false);
    Heart->add_mesh(heart_outline);

    Mesh *heart_background = object2d::CreateHeart(
            "Heart_icon_background", glm::vec2(-heart_size / 3, 0),
            heart_size * aspect_ratio, 30,
            color::RED,
            true);
    Heart->add_mesh(heart_background);

    // Shield
    Mesh *shield_outline = object2d::CreateShield(
            "Shield_icon_outline", glm::vec2(-heart_size / 3, 0),
            shield_size * aspect_ratio, 30,
            color::BLACK,
            false);
    Shield->add_mesh(shield_outline);

    Mesh *shield_background = object2d::CreateShield(
            "Shield_icon_background", glm::vec2(-heart_size / 3, 0),
            shield_size * aspect_ratio, 30,
            color::TEAL,
            true);
    Shield->add_mesh(shield_background);

    // Mana
    Mesh *mana_outline = object2d::CreateSnowflake(
            "Mana_icon_outline", glm::vec2(mana_size / 3, 0),
            mana_size * aspect_ratio,
            100,
            color::BLACK,
            false);
    Mana->add_mesh(mana_outline);

    Mesh *mana_shape = object2d::CreateSnowflake(
            "Mana_icon_shape", glm::vec2(mana_size / 3, 0),
            mana_size * aspect_ratio,
            100,
            color::BLACK,
            true);
    Mana_shape->add_mesh(mana_shape);

    Mesh *mana_background = object2d::CreateSnowflake(
            "Mana_icon_background", glm::vec2(mana_size / 3, 0),
            mana_size * aspect_ratio,
            100,
            color::SNOW,
            true);
    Mana->add_mesh(mana_background);

    background->move_by(glm::vec2((float)resolution.x / 2 - fieldSX / 2, (float)resolution.y / 2 - (fieldSY + 4 * line_width)));

    // Build Card Back Texture
    BackShape = card_shapes::build_back(resolution);

    // Build Card highlight Texture
    highlight = card_shapes::build_highlight(resolution);

    Mesh *hero_h = object2d::CreateRectangle(
            "Hero highlight", glm::vec2(0, 0),
            get_hero1().w, get_hero1().h,
            color::GOLD,
            false);
    highlight_hero->add_mesh(hero_h);

    Mesh *table_h = object2d::CreateRectangle(
            "Table highlight", glm::vec2(0, 0),
            get_field_rect().w, (float)resolution.y / 2 - (get_field_rect().h / 2 + 1 * line_width),
            color::GOLD,
            false);
    highlight_table->add_mesh(table_h);

    auto rect = get_turn_button_rect();

    // Build Turn End Button texture
    Mesh *button_background = object2d::CreateRectangle(
            "End_Turn_Button_Background", glm::vec2(0, 0),
            rect.w,
            rect.h,
            color::HARDWOOD,
            true);
    turn_button->add_mesh(button_background);

    auto draw_rect = get_draw1_rect();
    auto pos = draw_rect.get_pos();

    turn_button->move_at(rect.get_pos());

    Mesh *turn_rect = object2d::CreateRectangle(
            "Turn_rect", glm::vec2(0, 0),
            rect.w,
            rect.h,
            color::RED,
            true);
    turn_timer->add_mesh(turn_rect);
    turn_timer->move_at(rect.get_pos());

    // Create the arrow textures
    Mesh *shaft = object2d::CreateRectangle(
            "arrow_shaft", glm::vec2(0, -0.5f),
            1.0f, 1.0f,
            color::RED,
            true);
    arrow_shaft->add_mesh(shaft);

    Mesh *head = object2d::CreateTriangle(
            "arrow_head",
            { glm::vec2(0, -0.5f), glm::vec2(0, 0.5f), glm::vec2(1, 0) },
            color::RED,
            true);
    arrow_head->add_mesh(head);

    // Silence icon
    Mesh *silence_outline = object2d::CreateCircle(
            "Shield_icon_outline", glm::vec2(0, 0),
            CardSX * card_shapes::SHAPE_RATIO * cos(RADIANS(70.0f)), 32,
            color::BLACK,
            false);
    silence_icon->add_mesh(silence_outline);

    Mesh *silence_background = object2d::CreateCircle(
            "Shield_icon_background", glm::vec2(0, 0),
            CardSX * card_shapes::SHAPE_RATIO * cos(RADIANS(70.0f)), 32,
            color::RED,
            true);
    silence_icon->add_mesh(silence_background);
}

void RenderHandler::update_turn_timer(float ratio) {
    turn_timer->scale_at(glm::vec2(ratio, 1));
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

collision2d::Rectangle RenderHandler::get_draw1_rect(int index) {
    float CardSX = (float)resolution.x * card_shapes::SX_RATIO;
    float CardSY = (float)resolution.y * card_shapes::SY_RATIO;

    // fieldSX / fieldSY may be uninitialized
    float x = (float)resolution.x / 2 - fieldSX / 2 - (float)resolution.x * card_shapes::SX_RATIO * (1.5 + 0.2 * index);
    float y =(float)resolution.y / 2 - (fieldSY + 4 * line_width) + (float)resolution.y * card_shapes::SY_RATIO / 8;

    return collision2d::Rectangle(x, y, CardSX, CardSY);
}

collision2d::Rectangle RenderHandler::get_turn_button_rect() {
    auto draw_rect = get_draw1_rect();
    auto pos = draw_rect.get_pos();

    float CardSX = (float)resolution.x * card_shapes::SX_RATIO;
    float CardSY = (float)resolution.y * card_shapes::SY_RATIO;

    float x = pos.x;
    float y = (float)resolution.y / 2 - CardSY / 16;

    return collision2d::Rectangle(x, y, CardSX, CardSY / 8);
}

collision2d::Rectangle RenderHandler::get_hero1() {
    float x = ((float)resolution.x + fieldSX) / 2;
    float y = (float)resolution.y / 2 - fieldSY - 4 * line_width;

    float w = (float)resolution.x * hero_shapes::SX_RATIO;
    float h = (float)resolution.y * hero_shapes::SY_RATIO;

    return collision2d::Rectangle(x, y, w, h);
}

collision2d::Rectangle RenderHandler::get_hero2() {
    float x = ((float)resolution.x + fieldSX) / 2;
    float y = (float)resolution.y / 2 - 4 * line_width;

    float w = (float)resolution.x * hero_shapes::SX_RATIO;
    float h = (float)resolution.y * hero_shapes::SY_RATIO;

    return collision2d::Rectangle(x, y, w, h);
}

int RenderHandler::get_index_card() {
    return selected_card;
}

int RenderHandler::get_ally_index() {
    return selected_unit_ally;
}

int RenderHandler::get_enemy_index() {
    return selected_unit_enemy;
}

void RenderHandler::set_player1_lost() {
    player1_lost = true;
}

void RenderHandler::set_player2_lost() {
    player2_lost = true;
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

void RenderHandler::assign_ally_unit(int index) {
    selected_unit_ally = index;
}

void RenderHandler::assign_enemy_unit(int index) {
    selected_unit_enemy = index;
}

void RenderHandler::assign_ally_hov_unit(int index) {
    selected_unit_hov_ally = index;
}

void RenderHandler::assign_enemy_hov_unit(int index) {
    selected_unit_hov_enemy = index;
}

void RenderHandler::assign_ally_ready(bool val) {
    is_unit_ready = val;
}

void RenderHandler::assign_aiming(bool val) {
    aiming = val;
}

void RenderHandler::assign_aiming_from(int val) {
    aiming_from = val;
}

void RenderHandler::get_players(Player *player1, Player *player2) {
    this->player1 = player1;
    this->player2 = player2;
}

void RenderHandler::build_draw_list(std::vector<RenderItem> &items, float dt, bool is_player1_turn) {
    // Clear the items before adding shapes
    items.clear();

    // Render the background last
    items.push_back({ background, (int)(1 << 16) });

    items.push_back({ turn_button, 10 });
    items.push_back({ turn_timer, 9 });

    // Player 1
    if (!player1_lost) {
        // Draw highlight on table side
        if (is_player1_turn) {
            highlight_table->move_at(glm::vec2((float)resolution.x / 2 - fieldSX / 2, 0));
            items.push_back({ highlight_table, 100 });
        }

        // Draw hero
        {
            auto hero = player1->get_hero();
            auto hero_shape = hero->get_shape();

            hero_shape->move_at(get_hero1().get_pos());
            items.push_back({ hero_shape, 4 });

            glm::mat3 hero_m = hero_shape->group_matrix();

            int hp = hero->get_hp();
            int overlap_hp = 10;
            for (int i = 0; i < hp; i++) {
                int y_add = (i / overlap_hp) * heart_size * aspect_ratio + heart_size * aspect_ratio / 2;
                int x_add = (i % overlap_hp) * heart_size * aspect_ratio + heart_size * aspect_ratio / 2;

                glm::mat3 trans = hero_m * transform2d::Translate(get_hero1().get_size().x - x_add, y_add);
                items.push_back({ Heart, 2, trans });
            }

            int max_hp = hero->get_max_hp();
            for (int i = hp; i < max_hp; i++) {
                int y_add = (i / overlap_hp) * heart_size * aspect_ratio + heart_size * aspect_ratio / 2;
                int x_add = (i % overlap_hp) * heart_size * aspect_ratio + heart_size * aspect_ratio / 2;

                glm::mat3 trans = hero_m * transform2d::Translate(get_hero1().get_size().x - x_add, y_add);
                items.push_back({ Heart_shape, 2, trans });
            }

            // Draw Hero specials
            int specials = (hero->get_max_hp() - hero->get_hp()) / hero->get_hp_trigger();

            if (hero->get_do_shield_gain()) {
                float special_size = shield_size;
                ComplexShape *special_shape = Shield;

                for (int j = 0; j < specials; j++) {
                    int x_add = j * special_size * aspect_ratio + special_size * aspect_ratio / 2;
                    int y_add = special_size * aspect_ratio / 1.5f;

                    glm::mat3 trans = hero_m * transform2d::Translate(get_hero1().get_size().x - x_add, get_hero1().get_size().y - y_add);
                    items.push_back({ special_shape, 2, trans });
                }
            } else if (hero->get_do_damage()) {
                float special_size = sword_size;
                ComplexShape *special_shape = Attack;

                for (int j = 0; j < specials; j++) {
                    int x_add = j * special_size * aspect_ratio + special_size * aspect_ratio * 1.5;
                    int y_add = special_size * aspect_ratio * 1.25;

                    glm::mat3 trans = hero_m * transform2d::Translate(get_hero1().get_size().x - x_add, get_hero1().get_size().y - y_add) * transform2d::Scale(1.75, 1.75);
                    items.push_back({ special_shape, 2, trans });
                }
            } else if (hero->get_do_mana_reduction()) {
                float special_size = mana_size;
                ComplexShape *special_shape = Mana;

                for (int j = 0; j < specials; j++) {
                    int x_add = j * special_size * aspect_ratio * 3 + j * MANA_GAP * 2 + special_size * aspect_ratio * 3.5f;
                    int y_add = special_size * aspect_ratio * 2;

                    glm::mat3 trans = hero_m * transform2d::Translate(get_hero1().get_size().x - x_add, get_hero1().get_size().y - y_add) * transform2d::Scale(1.5, 1.5);
                    items.push_back({ special_shape, 2, trans });
                }
            }


            // Draw highlight
            // Comparing addresses like this feels kinda bad
            // if (current_player == player1) {
            //     highlight_hero->move_at(get_hero1().get_pos());
            //     items.push_back({ highlight_hero, 3 });
            // }
        }

        // Draw 1, 2 or 3 cards where the pile is
        size_t plr1_pile_size = player1->get_pile().size();
        for (int i = 0; i < 3; i++) {
            if (plr1_pile_size >= 1 + i) {
                items.push_back({
                    BackShape,
                    10 + i,
                    transform2d::Translate(
                        // (float)resolution.x / 2 - fieldSX / 2 - (float)resolution.x * card_shapes::SX_RATIO * (1.5 + 0.2 * i),
                        // (float)resolution.y / 2 - (fieldSY + 4 * line_width) + (float)resolution.y * card_shapes::SY_RATIO / 8
                        get_draw1_rect(i).x, get_draw1_rect(i).y
                    )
                });
            }
        }

        if (is_player1_turn) {
            if (plr1_pile_size > 0 && player1->get_to_take() > 0) {
                items.push_back({ highlight, 9, transform2d::Translate(get_draw1_rect(0).x, get_draw1_rect(0).y) });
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

            // Draw mana points
            int mana = c->get_def()->mana_cost;
            int mana_reduction = 0;

            if (player1->get_hero()->get_do_mana_reduction()) {
                mana_reduction = (player1->get_hero()->get_max_hp() - player1->get_hero()->get_hp()) / player1->get_hero()->get_hp_trigger();
                mana -= mana_reduction;
                if (mana < 0) {
                    mana_reduction += mana;
                    mana = 0;
                }
            }

            int overlap_mana = 4;
            for (int j = 0; j < mana; j++) {
                int x_add = j % overlap_mana * 2 * mana_size * aspect_ratio + (j % overlap_mana) * MANA_GAP;
                int y_add = (j / overlap_mana) * 2 * mana_size * aspect_ratio;

                glm::mat3 trans = card_m * transform2d::Translate(x_add, CardSY - y_add);
                items.push_back({ Mana, 9 + j + layer_change, trans });
            }

            for (int j = mana; j < mana + mana_reduction; j++) {
                int x_add = j % overlap_mana * 2 * mana_size * aspect_ratio + (j % overlap_mana) * MANA_GAP;
                int y_add = (j / overlap_mana) * 2 * mana_size * aspect_ratio;

                glm::mat3 trans = card_m * transform2d::Translate(x_add, CardSY - y_add);
                items.push_back({ Mana_shape, 9 + j + layer_change, trans });
            }

            // Draw health points
            int hp = c->get_def()->stats.hp;
            int overlap_hp = 5;
            for (int i = 0; i < hp; i++) {
                int y_add = i % overlap_hp * heart_size * aspect_ratio;
                int x_add = (i / overlap_hp) * heart_size * aspect_ratio;

                glm::mat3 trans = card_m * transform2d::Translate(CardSX - x_add,  y_add);
                items.push_back({ Heart, 9 + i + layer_change, trans });
            }

            // Draw attack points
            int attack = c->get_def()->stats.damage;
            int overlap_attack = 7;
            for (int i = 0; i < attack; i++) {
                int y_add = i % overlap_attack * sword_size * aspect_ratio / 2;
                int x_add = (i / overlap_attack) * sword_size * aspect_ratio / 1.5;

                glm::mat3 trans = card_m * transform2d::Translate(x_add, y_add);
                items.push_back({ Attack, 9 + i + layer_change, trans });
            }

            i++;
        }

        // Draw player field
        i = 0;
        auto field1 = player1->get_field()->get_units();
        auto size_f1 = field1.size();
        for (Unit *unit : field1) {
            float total = size_f1 * CardSX + (size_f1 - 1) * GAP;
            float x = ((float)resolution.x - total) / 2 + i * (CardSX + GAP);
            float y = ((float)resolution.y / 2 + fieldSY) / 2 - CardSY / 2;

            glm::vec2 center(x + CardSX / 2, y + CardSY / 2);
            glm::mat3 am = shape_anim::anim_matrix(unit->get_shapeanim(), center);
            int boost = unit->get_shapeanim().active ? ((is_player1_turn) ? -500 : -300) : 0;

            unit->get_shape()->move_at(glm::vec2(x, y));
            unit->get_shape()->scale_at(glm::vec2(1, 1));

            int layer_change = 0;

            if (((aiming && i == aiming_from) || i == selected_unit_hov_ally) && unit->can_be_used()) {
                layer_change = -900;
                if (aiming == false) {
                    unit->get_shape()->scale_at(glm::vec2(hover_scale_factor, hover_scale_factor));
                    unit->get_shape()->move_by(glm::vec2(CardSX * (1 - hover_scale_factor) / 2, CardSY * (1 - hover_scale_factor) / 2));
                } else if (i == aiming_from) {
                    unit->get_shape()->scale_at(glm::vec2(unit_scale_factor, unit_scale_factor));
                    unit->get_shape()->move_by(glm::vec2(CardSX * (1 - unit_scale_factor) / 2, CardSY * (1 - unit_scale_factor) / 2));
                }
            } else {
                unit->get_shape()->scale_at(glm::vec2(1, 1));
            }

            unit->get_shape()->flash(unit->get_shapeanim().flash);
            unit->get_shape()->flash_color(unit->get_shapeanim().flash_color);

            items.push_back({ unit->get_shape(), 50 + boost, am});

            glm::mat3 card_m = unit->get_shape()->group_matrix();

            if (unit->can_be_used() && is_player1_turn) {
                auto trans = am * card_m;
                items.push_back({ highlight, 40 + boost + layer_change, trans });
            }

            if (unit->has_been_silenced()) {
                // glm::vec2(CardSX / 2, CardSY * y_ratio),
                float ShapeSize = CardSX * card_shapes::SHAPE_RATIO * cos(RADIANS(70.0f));
                int y_add = CardSY / 2.0f;
                int x_add = CardSX / 2.0f;

                auto trans = am * card_m * transform2d::Translate(x_add, y_add);
                items.push_back({ silence_icon, 9 + boost + layer_change, trans });
            }

            // Draw health points
            int hp = unit->get_hp();
            int overlap_hp = 5;
            for (int i = 0; i < hp; i++) {
                int y_add = i % overlap_hp * heart_size * aspect_ratio;
                int x_add = CardSX - (i / overlap_hp) * heart_size * aspect_ratio;

                auto trans = am * card_m * transform2d::Translate(x_add, y_add);
                items.push_back({ Heart, 9 + i + boost + layer_change, trans });
            }

            int max_hp = unit->get_max_hp();
            for (int i = hp; i < max_hp; i++) {
                int y_add = i % overlap_hp * heart_size * aspect_ratio;
                int x_add = CardSX - (i / overlap_hp) * heart_size * aspect_ratio;

                auto trans = am * card_m * transform2d::Translate(x_add, y_add);
                items.push_back({ Heart_shape, 9 + i + boost + layer_change, trans });
            }

            // Draw attack points
            int attack = unit->get_damage();
            int overlap_attack = 7;
            for (int i = 0; i < attack; i++) {
                int y_add = i % overlap_attack * sword_size * aspect_ratio / 2;
                int x_add = (i / overlap_attack) * sword_size * aspect_ratio / 1.5;

                auto trans = am * card_m * transform2d::Translate(x_add, y_add);
                items.push_back({ Attack, 9 + i + boost + layer_change, trans });
            }

            // Draw shield points
            int shield = unit->get_shield();
            for (int i = 0; i < shield; i++) {
                int y_add = i * shield_size * aspect_ratio / 3;
                int x_add = CardSX / 2 + shield_size * aspect_ratio / 4;

                auto trans = am * card_m * transform2d::Translate(x_add, y_add);
                items.push_back({ Shield, 9 + i + boost + layer_change, trans });
            }

            i++;
        }

        // Draw current mana crystals
        int mana = player1->get_mana();
        float x_pos = ((float)resolution.x - ((float)resolution.x - fieldSX) / 2) + (float)resolution.x * 1 / 128;
        float y_pos = ((float)resolution.y / 2 - fieldSY) * 7 / 8;
        for (int i = 0; i < mana; i++) {
            int x_add = i * 2 * mana_size * aspect_ratio + i * MANA_GAP;

            glm::mat3 trans = transform2d::Translate(x_add + x_pos, y_pos);
            items.push_back({ Mana, 9 + i, trans });
        }

        // Draw unavalible mana crystals until we reach maximum
        for (int i = mana; i < player1->get_mana_max(); i++) {
            int x_add = i * 2 * mana_size * aspect_ratio + i * MANA_GAP;

            glm::mat3 trans = transform2d::Translate(x_add + x_pos, y_pos);
            items.push_back({ Mana_shape, 9 + i, trans });
        }
    }


    // Player 2
    if (!player2_lost) {
        // Draw highlight on table side
        if (!is_player1_turn) {
            float x_pos = (float)resolution.x / 2 - fieldSX / 2;
            float y_pos = (float)resolution.y / 2 + fieldSY;
            highlight_table->move_at(glm::vec2(x_pos, y_pos));
            items.push_back({ highlight_table, 100 });
        }

        // Draw hero
        {
            auto hero = player2->get_hero();
            auto hero_shape = hero->get_shape();

            hero_shape->move_at(get_hero2().get_pos());
            items.push_back({ hero_shape, 4 });

            glm::mat3 hero_m = hero_shape->group_matrix();

            int hp = hero->get_hp();
            int overlap_hp = 10;
            for (int i = 0; i < hp; i++) {
                int y_add = (i / overlap_hp) * heart_size * aspect_ratio + heart_size * aspect_ratio / 2;
                int x_add = (i % overlap_hp) * heart_size * aspect_ratio + heart_size * aspect_ratio / 2;

                glm::mat3 trans = hero_m * transform2d::Translate(get_hero1().get_size().x - x_add, y_add + 0);
                items.push_back({ Heart, 3, trans });
            }

            int max_hp = hero->get_max_hp();
            for (int i = hp; i < max_hp; i++) {
                int y_add = (i / overlap_hp) * heart_size * aspect_ratio + heart_size * aspect_ratio / 2;
                int x_add = (i % overlap_hp) * heart_size * aspect_ratio + heart_size * aspect_ratio / 2;

                glm::mat3 trans = hero_m * transform2d::Translate(get_hero1().get_size().x - x_add, y_add);
                items.push_back({ Heart_shape, 3, trans });
            }

            // Draw Hero specials
            int specials = (hero->get_max_hp() - hero->get_hp()) / hero->get_hp_trigger();

            if (hero->get_do_shield_gain()) {
                float special_size = shield_size;
                ComplexShape *special_shape = Shield;

                for (int j = 0; j < specials; j++) {
                    int x_add = j * special_size * aspect_ratio + special_size * aspect_ratio / 2;
                    int y_add = special_size * aspect_ratio / 1.5f;

                    glm::mat3 trans = hero_m * transform2d::Translate(get_hero1().get_size().x - x_add, get_hero1().get_size().y - y_add);
                    items.push_back({ special_shape, 2, trans });
                }
            } else if (hero->get_do_damage()) {
                float special_size = sword_size;
                ComplexShape *special_shape = Attack;

                for (int j = 0; j < specials; j++) {
                    int x_add = j * special_size * aspect_ratio + special_size * aspect_ratio * 1.5;
                    int y_add = special_size * aspect_ratio * 1.25;

                    glm::mat3 trans = hero_m * transform2d::Translate(get_hero1().get_size().x - x_add, get_hero1().get_size().y - y_add) * transform2d::Scale(1.75, 1.75);
                    items.push_back({ special_shape, 2, trans });
                }
            } else if (hero->get_do_mana_reduction()) {
                float special_size = mana_size;
                ComplexShape *special_shape = Mana;

                for (int j = 0; j < specials; j++) {
                    int x_add = j * special_size * aspect_ratio * 3 + j * MANA_GAP * 2 + special_size * aspect_ratio * 3.5f;
                    int y_add = special_size * aspect_ratio * 2;

                    glm::mat3 trans = hero_m * transform2d::Translate(get_hero1().get_size().x - x_add, get_hero1().get_size().y - y_add) * transform2d::Scale(1.5, 1.5);
                    items.push_back({ special_shape, 2, trans });
                }
            }
        }

        // Draw 1, 2 or 3 cards where the pile is
        size_t plr2_pile_size = player2->get_pile().size();

        for (int i = 0; i < 3; i++) {
            auto trans = transform2d::Translate(
                (float)resolution.x / 2 - fieldSX / 2 - (float)resolution.x * card_shapes::SX_RATIO * (1.5 + 0.2 * i),
                (float)resolution.y / 2 + (float)resolution.y * card_shapes::SY_RATIO / 8);
            if (plr2_pile_size >= 1 + i) {
                items.push_back({ BackShape, 10 + i, trans });
            }
        }

        // Draw player hand
        size_t i = 0;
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

        // Draw player field
        i = 0;

        float CardSX = (float)resolution.x * card_shapes::SX_RATIO;
        float CardSY = (float)resolution.y * card_shapes::SY_RATIO;

        auto field2 = player2->get_field()->get_units();
        auto size_f2 = field2.size();
        for (Unit *unit : field2) {
            float total = size_f2 * CardSX + (size_f2 - 1) * GAP;
            float x = ((float)resolution.x - total) / 2 + i * (CardSX + GAP);
            float y = (float)resolution.y / 2 + (fieldSY / 2) - (CardSY / 2);

            glm::vec2 center(x + CardSX / 2, y + CardSY / 2);
            glm::mat3 am = shape_anim::anim_matrix(unit->get_shapeanim(), center);
            int boost = unit->get_shapeanim().active ? ((!is_player1_turn) ? -500 : -300) : 0;

            unit->get_shape()->move_at(glm::vec2(x, y));
            unit->get_shape()->scale_at(glm::vec2(1, 1));

            unit->get_shape()->flash(unit->get_shapeanim().flash);
            unit->get_shape()->flash_color(unit->get_shapeanim().flash_color);

            items.push_back({ unit->get_shape(), 50 + boost, am});

            if (unit->can_be_used() && !is_player1_turn) {
                items.push_back({ highlight, 40 + boost, am * transform2d::Translate(x, y) });
            }

            auto card_m = unit->get_shape()->group_matrix();

            if (unit->has_been_silenced()) {
                // glm::vec2(CardSX / 2, CardSY * y_ratio),
                float ShapeSize = CardSX * card_shapes::SHAPE_RATIO * cos(RADIANS(70.0f));
                int y_add = CardSY / 2.0f;
                int x_add = CardSX / 2.0f;

                auto trans = am * card_m * transform2d::Translate(x_add, y_add);
                items.push_back({ silence_icon, 9 + boost, trans });
            }

            // Draw health points
            int hp = unit->get_hp();
            int overlap_hp = 5;
            for (int i = 0; i < hp; i++) {
                int y_add = i % overlap_hp * heart_size * aspect_ratio;
                int x_add = (i / overlap_hp) * heart_size * aspect_ratio;
                items.push_back({ Heart, 9 + i + boost, am * transform2d::Translate(x + CardSX - x_add, y + y_add) });
            }

            int max_hp = unit->get_max_hp();
            for (int i = hp; i < max_hp; i++) {
                int y_add = i % overlap_hp * heart_size * aspect_ratio;
                int x_add = (i / overlap_hp) * heart_size * aspect_ratio;
                items.push_back({ Heart_shape, 9 + i + boost, am * transform2d::Translate(x + CardSX - x_add, y + y_add) });
            }

            // Draw attack points
            int attack = unit->get_damage();
            int overlap_attack = 7;
            for (int i = 0; i < attack; i++) {
                int y_add = i % overlap_attack * sword_size * aspect_ratio / 2;
                int x_add = (i / overlap_attack) * sword_size * aspect_ratio / 1.5;
                items.push_back({ Attack, 9 + i + boost, am * transform2d::Translate(x + x_add, y + y_add) });
            }

            // Draw shield points
            int shield = unit->get_shield();
            for (int i = 0; i < shield; i++) {
                int y_add = i * shield_size * aspect_ratio / 3;
                int x_add = CardSX / 2 + shield_size * aspect_ratio / 4;

                auto trans = am * card_m * transform2d::Translate(x_add, y_add);
                items.push_back({ Shield, 9 + i + boost, trans });
            }

            i++;
        }

        // Draw current mana crystals
        int mana = player2->get_mana();
        float x_pos = ((float)resolution.x - ((float)resolution.x - fieldSX) / 2) + (float)resolution.x * 1 / 128;
        float y_pos = (float)resolution.y - ((float)resolution.y / 2 - fieldSY) * 7 / 8;
        for (int i = 0; i < mana; i++) {
            int x_add = i * 2 * mana_size + i * MANA_GAP;

            glm::mat3 trans = transform2d::Translate(x_add + x_pos, y_pos);
            items.push_back({ Mana, 9 + i, trans });
        }

        // Draw unavalible mana crystals until we reach maximum
        for (int i = mana; i < player2->get_mana_max(); i++) {
            int x_add = i * 2 * mana_size + i * MANA_GAP;

            glm::mat3 trans = transform2d::Translate(x_add + x_pos, y_pos);
            items.push_back({ Mana_shape, 9 + i, trans });
        }
    }
}

void RenderHandler::add_arrow_to_render(std::vector<RenderItem> &items, glm::vec2 start, glm::vec2 end) {
    const float thickness = 10.0f;
    const float head_width = 36.0f;
    const float head_len_max = 40.0f;

    glm::vec2 direction = end - start;
    float len = glm::length(direction);

    if (len < 1.0f) {
        return;
    }

    float head_len = std::min(head_len_max, len);
    float shaft_len = len - head_len;

    glm::mat3 base = transform2d::Translate(start.x, start.y) *
                    transform2d::Rotate(atan2(direction.y, direction.x));

    if (shaft_len > 0.0f) {
        items.push_back({ arrow_shaft, -100000, base * transform2d::Scale(shaft_len, thickness) });
    }

    items.push_back({ arrow_head, -100000, base * transform2d::Translate(shaft_len, 0) * transform2d::Scale(head_len, head_width) });
}
