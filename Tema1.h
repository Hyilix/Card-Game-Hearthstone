#pragma once

#include <iostream>

#include "components/simple_scene.h"
#include "utils/glm_utils.h"
#include "utils/gl_utils.h"
#include "core/engine.h"

#include "gameplay/GameplayHandler.h"
#include "render/handle/RenderHandler.h"
#include "render/color/Color.h"
#include "object2d/complex_shape/ComplexShape.h"
#include "object2d/collision2d/handle/CollisionHandler.h"
#include "object2d/collision2d/collision2d.h"

#include "tween_system/TweenSystem.h"

#define LINE_WIDTH 2

#define DEFAULT_SHADER shaders["VertexColor"]

class Tema1 : public gfxc::SimpleScene {
    public:
        Tema1();
        ~Tema1();

        // Engine Functions
        void Init() override;

    private:
        // Engine functions
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        // Input functions
        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

        // Render wrap
        void render_shape(Mesh *mesh, const glm::mat3 &modelMatrix, Shader *shader);
        void render_shape(Mesh *mesh, const glm::mat3 &modelMatrix, const color::Color &color);
        void render_shape(ComplexShape *shape, const glm::mat3 &modelMatrix, Shader *shader);
        void render_shape(ComplexShape *shape, const glm::mat3 &modelMatrix, const color::Color &color);

        // Handlers
        GameplayHandler *gameplay_handler = nullptr;
        RenderHandler *render_handler = nullptr;
        CollisionHandler *collision_handler = nullptr;

        std::vector<RenderHandler::RenderItem> items;
        bool aiming = false;
        glm::vec2 aim_from, cursor;

        // Game end variables
        bool game_ended = false;
        float end_timer = 5.0f; // seconds
    };

