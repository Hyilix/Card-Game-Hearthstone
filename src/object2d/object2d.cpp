#include "object2d.h"

Mesh *object2D::CreateTriangle(
    const std::string name,
    const std::array<glm::vec3, 3> &verts,
    const std::array<Color, 3> &colors,
    bool fill
) {
    std::vector<VertexFormat> vertices {
        VertexFormat(verts[0], colors[0].to_vec3()),
        VertexFormat(verts[1], colors[1].to_vec3()),
        VertexFormat(verts[2], colors[2].to_vec3()),
    };

    std::vector<unsigned int> indices {
        0, 1, 2,
    };

    Mesh *shape = new Mesh(name);

    shape->SetDrawMode(fill ? GL_TRIANGLES : GL_LINE_LOOP);
    shape->InitFromData(vertices, indices);

    return shape;
}

Mesh *object2D::CreateSquare(
    const std::string name,
    glm::vec3 corner,
    float length,
    Color color,
    bool fill
) {
    std::vector<VertexFormat> vertices {
        VertexFormat(corner, color.to_vec3()),
        VertexFormat(corner + glm::vec3(length, 0, 0), color.to_vec3()),
        VertexFormat(corner + glm::vec3(length, length, 0), color.to_vec3()),
        VertexFormat(corner + glm::vec3(0, length, 0), color.to_vec3()),
    };

    std::vector<unsigned int> indices {
        0, 1, 2, 3,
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
