#pragma once

#include <vector>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"

#include "render/color/Color.h"
#include "transform2D.h"

class ComplexShape {
    public:
        ComplexShape();
        ~ComplexShape();

        struct Part {
            Mesh *mesh;
            glm::mat3 local; // Local transform of the part
        };

        const std::vector<Part> &get_parts() const;
        bool add_mesh(Mesh *mesh);

        glm::mat3 group_matrix() const;

        void move_by(glm::vec2 amount);
        void rotate_by(float amount);
        void scale_by(glm::vec2 amount);

        void move_at(glm::vec2 amount);
        void rotate_at(float amount);
        void scale_at(glm::vec2 amount);

    private:
        std::vector<Part> parts;

        // Shape attributes
        glm::vec2 corner = glm::vec2(0, 0);
        float rotation = 0;
        glm::vec2 scale = glm::vec2(1, 1);
};
