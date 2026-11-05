#pragma once

#include <array>
#include <vector>

#include "components/simple_scene.h"
#include "utils/glm_utils.h"
#include "utils/gl_utils.h"
#include "core/engine.h"

#include "render/color/Color.h"
#include "render/ui/surface/Surface.h"
#include "player/Player.h"
#include "cards/card_def.h"
#include "object2d/complex_shape/ComplexShape.h"
#include "cards/CardShapes.h"

#include "transform2D.h"

#define GAP 20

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
        void update(float deltaTimeSeconds);

        void get_players(Player *player1, Player *player2);

        // "items" will fill with stuff to draw
        void build_draw_list(std::vector<RenderItem> &items);

    private:
        float sword_size = 50.0f;
        float heart_size = 40.0f;
        float mana_size = 20.0f;

        Surface *surface = nullptr;

        ComplexShape *background = nullptr;
        ComplexShape *BackShape = nullptr;

        // Card stats
        ComplexShape *Heart = nullptr;
        ComplexShape *Attack = nullptr;
        ComplexShape *Mana = nullptr;

        Player *player1 = nullptr;
        Player *player2 = nullptr;

        glm::ivec2 resolution;

        float line_width = 1;

        float fieldSX;
        float fieldSY;
};
