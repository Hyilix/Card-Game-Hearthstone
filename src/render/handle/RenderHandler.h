#pragma once

#include <array>
#include <vector>

#include "components/simple_scene.h"
#include "glm/detail/compute_vector_relational.hpp"
#include "object2d/collision2d/collision2d.h"
#include "utils/glm_utils.h"
#include "utils/gl_utils.h"
#include "core/engine.h"

#include "render/color/Color.h"
#include "render/ui/surface/Surface.h"
#include "player/Player.h"
#include "cards/card_def.h"
#include "object2d/complex_shape/ComplexShape.h"
#include "cards/CardShapes.h"
#include "heroes/HeroShapes.h"

#include "tween_system/shape_anim.h"

#include "transform2D.h"

#define GAP 20
#define MANA_GAP 5

class RenderHandler {
    public:
        struct RenderItem {
            ComplexShape *shape;
            int layer;  // Lower is drawn first
            glm::mat3 matrix;

            RenderItem(ComplexShape *shape, int layer, glm::mat3 matrix = glm::mat3(1))
                : shape(shape), layer(layer), matrix(matrix) {}
        };

        RenderHandler();
        ~RenderHandler();

        void load_meshes(glm::ivec2 resolution, float line_width);
        void update_turn_timer(float deltaTimeSeconds);

        glm::vec2 get_card_size();
        collision2d::Rectangle get_field_rect();
        collision2d::Rectangle get_draw1_rect(int index = 0);
        collision2d::Rectangle get_turn_button_rect();
        collision2d::Rectangle get_hero1();
        collision2d::Rectangle get_hero2();
        int get_index_card();
        int get_ally_index();
        int get_enemy_index();

        void set_player1_lost();
        void set_player2_lost();

        void assign_selected_card(int index, bool selected);
        void assign_index_card(int index);
        void assign_state_card(bool selected);
        void update_mouse_position(int x, int y);
        void assign_ally_unit(int index);
        void assign_enemy_unit(int index);
        void assign_ally_hov_unit(int index);
        void assign_enemy_hov_unit(int index);
        void assign_ally_ready(bool val);
        void assign_aiming(bool val);
        void assign_aiming_from(int val);

        void get_players(Player *player1, Player *player2);

        // "items" will fill with stuff to draw
        void build_draw_list(std::vector<RenderItem> &items, float dt, bool is_player1_turn);
        void add_arrow_to_render(std::vector<RenderItem> &items, glm::vec2 start, glm::vec2 end);

    private:
        const float base_res_x = 2560;
        const float base_res_y = 1440;

        const float sword_size = 50.0f;
        const float heart_size = 40.0f;
        const float mana_size = 20.0f;
        const float shield_size = 70.0f;

        const float hover_scale_factor = 1.05;
        const float selected_scale_factor = 1.3;
        const float unit_scale_factor = 1.15;

        float turn_buttonSX;
        float turn_buttonSY;

        Surface *surface = nullptr;

        // Misc
        ComplexShape *background = nullptr;
        ComplexShape *BackShape = nullptr;
        ComplexShape *turn_button = nullptr;
        ComplexShape *turn_timer = nullptr;
        ComplexShape *silence_icon = nullptr;

        // Hightlight
        ComplexShape *highlight = nullptr;
        ComplexShape *highlight_hero = nullptr;
        ComplexShape *highlight_table = nullptr;

        // Card stats
        ComplexShape *Heart = nullptr;
        ComplexShape *Heart_shape = nullptr;
        ComplexShape *Attack = nullptr;
        ComplexShape *Attack_shape = nullptr;
        ComplexShape *Mana = nullptr;
        ComplexShape *Mana_shape = nullptr;
        ComplexShape *Shield = nullptr;

        // Arrow pointer
        ComplexShape *arrow_head = nullptr;
        ComplexShape *arrow_shaft = nullptr;

        Player *player1 = nullptr;
        Player *player2 = nullptr;

        glm::ivec2 resolution;
        // A hack used to keep shapes constant looking,
        // by comparing to a base resolution
        float aspect_ratio;

        float line_width = 1;

        float fieldSX;
        float fieldSY;

        // Sucks that I have state information in the render handler
        int selected_card = -1;
        int selected_unit_ally = -1;
        int selected_unit_enemy = -1;
        int selected_unit_hov_ally = -1;
        int selected_unit_hov_enemy = -1;
        bool is_selected = false;
        bool is_unit_ready = false;

        bool aiming = false;
        int aiming_from = -1;

        int mouse_x = 0;
        int mouse_y = 0;

        bool player1_lost = false;
        bool player2_lost = false;
};
