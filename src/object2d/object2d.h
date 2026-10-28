#pragma once

#include <string>
#include <array>

#include "core/gpu/mesh.h"
#include "glm/ext/vector_float3.hpp"

#include "render/color/Color.h"

namespace object2D {
    // Create a triangle from a set of vertices
    Mesh *CreateTriangle(const std::string name,
                        const std::array<glm::vec3, 3> &verts,
                        const std::array<Color, 3> &colors,
                        bool fill = true);

    Mesh *CreateSquare(const std::string name,
                        glm::vec3 corner,
                        float length,
                        Color color,
                        bool fiil = true);
}
