#pragma once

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

class RenderHandler {
    public:
        RenderHandler();
        ~RenderHandler();

        void load_meshes(glm::ivec2 resolution, float line_width, Player *player1, Player *player2);

        void update(float deltaTimeSeconds);

        ComplexShape *get_background();

        Card *TestCard = nullptr;
        ComplexShape *TestShape = nullptr;

    private:
        Surface *surface = nullptr;

        ComplexShape *background = nullptr;
};
