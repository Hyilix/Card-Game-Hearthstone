#pragma once

#include <string>
#include <array>

#include "core/gpu/mesh.h"
#include "glm/ext/vector_float3.hpp"

#include "render/color/Color.h"

#define TO_3D(vec2) (glm::vec3((vec2).x, (vec2).y, object2d::LEVEL))

namespace object2d {
    static float LEVEL = 1;

    // Create a triangle from a set of vertices
    Mesh *CreateTriangle(const std::string name,
                        const std::array<glm::vec2, 3> &verts,
                        const std::array<color::Color, 3> &colors,
                        bool fill = true);

    Mesh *CreateTriangle(const std::string name,
                        const std::array<glm::vec2, 3> &verts,
                        const color::Color &color,
                        bool fill = true);

    Mesh *CreateSquare(const std::string name,
                        glm::vec2 corner,
                        float length,
                        const color::Color &color,
                        bool fill = true);

    Mesh *CreateSquare(const std::string name,
                        glm::vec2 corner,
                        float length,
                        const std::array<color::Color, 4> &color,
                        bool fill = true);

    Mesh *CreateRectangle(const std::string name,
                        glm::vec2 corner,
                        float length,
                        float height,
                        const color::Color &color,
                        bool fill = true);

    Mesh *CreateRectangle(const std::string name,
                        glm::vec2 corner,
                        float length,
                        float height,
                        const std::array<color::Color, 4> &color,
                        bool fill = true);

    // TODO: Implement these
    Mesh *CreateHexagon(const std::string name,
                        glm::vec2 corner,
                        float length,
                        const color::Color &color,
                        bool fill = true);

    Mesh *CreateHexagon(const std::string name,
                        glm::vec2 corner,
                        float length,
                        const std::array<color::Color, 6> &color,
                        bool fill = true);
}
