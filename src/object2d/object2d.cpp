#include "object2d.h"
#include "core/gpu/vertex_format.h"
#include "utils/gl_utils.h"

Mesh *object2d::CreateTriangle(
    const std::string name,
    const std::array<glm::vec2, 3> &verts,
    const std::array<color::Color, 3> &colors,
    bool fill
) {
    std::vector<VertexFormat> vertices {
        VertexFormat(TO_3D(verts[0]), colors[0].to_vec3()),
        VertexFormat(TO_3D(verts[1]), colors[1].to_vec3()),
        VertexFormat(TO_3D(verts[2]), colors[2].to_vec3()),
    };
    object2d::LEVEL++;

    std::vector<unsigned int> indices {
        0, 1, 2,
    };

    Mesh *shape = new Mesh(name);

    shape->SetDrawMode(fill ? GL_TRIANGLES : GL_LINE_LOOP);
    shape->InitFromData(vertices, indices);

    return shape;
}

Mesh *object2d::CreateTriangle(
    const std::string name,
    const std::array<glm::vec2, 3> &verts,
    const color::Color &color,
    bool fill
) {
    return object2d::CreateTriangle(name, verts, { color, color, color }, fill);
}

Mesh *object2d::CreateSquare(
    const std::string name,
    glm::vec2 corner,
    float length,
    const color::Color &color,
    bool fill
) {
    return object2d::CreateRectangle(name, corner, length, length, color, fill);
}

Mesh *object2d::CreateSquare(
    const std::string name,
    glm::vec2 corner,
    float length,
    const std::array<color::Color, 4> &colors,
    bool fill
) {
    return object2d::CreateRectangle(name, corner, length, length, colors, fill);
}

Mesh *object2d::CreateRectangle(
    const std::string name,
    glm::vec2 corner,
    float length,
    float height,
    const color::Color &color,
    bool fill
) {
    std::vector<VertexFormat> vertices {
        VertexFormat(TO_3D(corner), color.to_vec3()),
        VertexFormat(TO_3D(corner) + glm::vec3(length, 0, 0), color.to_vec3()),
        VertexFormat(TO_3D(corner) + glm::vec3(length, height, 0), color.to_vec3()),
        VertexFormat(TO_3D(corner) + glm::vec3(0, height, 0), color.to_vec3()),
    };
    object2d::LEVEL++;

    std::vector<unsigned int> indices {
        0, 1, 2, 3
    };

    Mesh *shape = new Mesh(name);

    shape->SetDrawMode(fill ? GL_TRIANGLES : GL_LINE_LOOP);

    if (fill) {
        indices.emplace_back(0);
        indices.emplace_back(2);
    }

    shape->InitFromData(vertices, indices);

    return shape;
}

Mesh *object2d::CreateRectangle(
    const std::string name,
    glm::vec2 corner,
    float length,
    float height,
    const std::array<color::Color, 4> &color,
    bool fill
) {
    std::vector<VertexFormat> vertices {
        VertexFormat(TO_3D(corner), color[0].to_vec3()),
        VertexFormat(TO_3D(corner) + glm::vec3(length, 0, 0), color[1].to_vec3()),
        VertexFormat(TO_3D(corner) + glm::vec3(length, height, 0), color[2].to_vec3()),
        VertexFormat(TO_3D(corner) + glm::vec3(0, height, 0), color[3].to_vec3()),
    };
    object2d::LEVEL++;

    std::vector<unsigned int> indices {
        0, 1, 2, 3
    };

    Mesh *shape = new Mesh(name);

    shape->SetDrawMode(fill ? GL_TRIANGLES : GL_LINE_LOOP);

    if (fill) {
        indices.emplace_back(0);
        indices.emplace_back(2);
    }

    shape->InitFromData(vertices, indices);

    return shape;
}
