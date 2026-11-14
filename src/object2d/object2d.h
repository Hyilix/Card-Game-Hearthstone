#pragma once

#include <iostream>
#include <string>
#include <array>

#include "core/gpu/mesh.h"
#include "glm/ext/vector_float3.hpp"

#include "render/color/Color.h"
#include "collision2d/collision2d.h"

//#define TO_3D(vec2) (glm::vec3((vec2).x, (vec2).y, object2d::LEVEL))
#define TO_3D(vec2) (glm::vec3((vec2).x, (vec2).y, 0))

namespace object2d {
    static float LEVEL = 0.1f;
    static const float PI_VAL = 3.1415;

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

    // Mesh *CreateRectangleRotated(const std::string name,
    //                     glm::vec2 center,
    //                     float length,
    //                     float angle,
    //                     const std::array<color::Color, 4> &color,
    //                     bool fill = true);

    Mesh *CreateRectangleRotatedCut(const std::string name,
                        glm::vec2 corner,
                        float length,
                        float height,
                        float angle,
                        glm::vec2 limit1,
                        glm::vec2 limit2,
                        const color::Color &color,
                        bool fill = true);

    // Mesh *CreateRectangleRotated(const std::string name,
    //                     glm::vec2 corner,
    //                     float length,
    //                     float height,
    //                     float angle,
    //                     const color::Color &color,
    //                     bool fill = true);

    Mesh *CreateCircle(const std::string name,
                        glm::vec2 corner,
                        float radius,
                        int segments,
                        const color::Color &color,
                        bool fill = true);

    Mesh *CreateCircle(const std::string name,
                        glm::vec2 corner,
                        float radius,
                        int segments,
                        const std::vector<color::Color> &color,
                        bool fill = true);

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

    Mesh *CreateHeart(const std::string name,
                        glm::vec2 center,
                        float length,
                        int segments,
                        const color::Color &color,
                        bool fill = true);

    Mesh *CreateSnowflake(const std::string name,
                        glm::vec2 center,
                        float length,
                        int segments,
                        const color::Color &color,
                        bool fill = true);

    Mesh *CreateSword(const std::string name,
                    glm::vec2 center,
                    float length,
                    float angle,
                    const color::Color &color,
                    bool fill = true);

    Mesh *CreateShield(const std::string name,
                        glm::vec2 center,
                        float length,
                        int segments,
                        const color::Color &color,
                        bool fill = true);
}
