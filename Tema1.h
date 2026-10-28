#pragma once

#include <iostream>

#include "components/simple_scene.h"
#include "utils/glm_utils.h""
#include "utils/gl_utils.h"
#include "core/engine.h"

#include "gameplay/GameplayHandler.h"
#include "object2d/object2d.h"
#include "transform2D.h"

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

        // Gameplay handler
        GameplayHandler *gameplay_handler;
    };

