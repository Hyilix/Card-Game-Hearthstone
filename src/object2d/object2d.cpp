#include "object2d.h"
#include "core/gpu/vertex_format.h"
#include "glm/ext/vector_float3.hpp"
#include "object2d/collision2d/collision2d.h"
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
    object2d::LEVEL += 0.1f;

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
    object2d::LEVEL += 0.1f;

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
    object2d::LEVEL += 0.1f;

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

Mesh *object2d::CreateRectangleRotatedCut(
    const std::string name,
    glm::vec2 corner,
    float length,
    float height,
    float angle,
    glm::vec2 limit1,
    glm::vec2 limit2,
    const color::Color &color,
    bool fill
) {
    const float offset = length * tan(angle);

    std::vector<VertexFormat> vertices {
    };

    std::vector<unsigned int> indices {
    };

    int index_counter = 0;

    glm::vec3 first = TO_3D(corner) + glm::vec3(0, -height / 2, 0);
    glm::vec3 second = TO_3D(corner) + glm::vec3(0, +height / 2, 0);
    glm::vec3 third = TO_3D(corner) + glm::vec3(length, offset + height / 2, 0);
    glm::vec3 fourth = TO_3D(corner) + glm::vec3(length, offset - height / 2, 0);

    auto result_first = collision2d::line_line(first.x, first.y, fourth.x, fourth.y, limit1.x, limit1.y, (limit2.x + limit1.x) / 2, limit1.y);

    if (result_first.first) {
        vertices.push_back(VertexFormat(TO_3D(result_first.second), color.to_vec3()));
        indices.push_back(index_counter++);

        vertices.push_back(VertexFormat(TO_3D(limit1), color.to_vec3()));
        indices.push_back(index_counter++);
    } else {
        vertices.push_back(VertexFormat(first, color.to_vec3()));
        indices.push_back(index_counter++);
    }

    auto result_second = collision2d::line_line(second.x, second.y, third.x, third.y, limit1.x, limit2.y, (limit2.x + limit1.x) / 2, limit2.y);

    if (result_second.first) {
        vertices.push_back(VertexFormat(TO_3D(result_second.second), color.to_vec3()));
        indices.push_back(index_counter++);

        vertices.push_back(VertexFormat(TO_3D(glm::vec2(limit1.x, limit2.y)), color.to_vec3()));
        indices.push_back(index_counter++);
    } else {
        vertices.push_back(VertexFormat(second, color.to_vec3()));
        indices.push_back(index_counter++);
    }

    auto result_third = collision2d::line_line(second.x, second.y, third.x, third.y, (limit1.x + limit2.x) / 2, limit2.y, limit2.x, limit2.y);

    if (result_third.first) {
        vertices.push_back(VertexFormat(TO_3D(result_third.second), color.to_vec3()));
        indices.push_back(index_counter++);

        vertices.push_back(VertexFormat(TO_3D(limit2), color.to_vec3()));
        indices.push_back(index_counter++);
    } else {
        vertices.push_back(VertexFormat(third, color.to_vec3()));
        indices.push_back(index_counter++);
    }

    auto result_fourth = collision2d::line_line(first.x, first.y, fourth.x, fourth.y, (limit1.x + limit2.x) / 2, limit1.y, limit2.x, limit1.y);

    if (result_fourth.first) {
        vertices.push_back(VertexFormat(TO_3D(result_fourth.second), color.to_vec3()));
        indices.push_back(index_counter++);

        vertices.push_back(VertexFormat(TO_3D(glm::vec2(limit2.x, limit1.y)), color.to_vec3()));
        indices.push_back(index_counter++);
    } else {
        vertices.push_back(VertexFormat(fourth, color.to_vec3()));
        indices.push_back(index_counter++);
    }

    object2d::LEVEL += 0.1f;

    Mesh *shape = new Mesh(name);

    shape->SetDrawMode(fill ? GL_TRIANGLE_STRIP : GL_LINE_LOOP);

    if (fill) {
        indices.push_back(0);
        indices.push_back(2);
    }

    shape->InitFromData(vertices, indices);

    return shape;
}

Mesh *object2d::CreateCircle(
    const std::string name,
    glm::vec2 corner,
    float radius,
    int segments,
    const std::vector<color::Color> &color,
    bool fill
) {
    std::vector<VertexFormat> vertices {
        VertexFormat(TO_3D(corner), color[0].to_vec3()),
    };

    std::vector<unsigned int> indices {};

    if (fill) {
        indices.push_back(0);
    }

    for (int i = 0; i < segments; i++) {
        float angle = 2.0f * object2d::PI_VAL * i / segments;
        glm::vec2 pos(radius * cos(angle), radius * sin(angle));
        vertices.push_back(VertexFormat(TO_3D(corner) + TO_3D(pos), color[i].to_vec3()));
    }
    object2d::LEVEL += 0.1f;

    for (int i = 1; i <= segments; i++) {
        indices.push_back(i);
    }

    indices.push_back(1);

    Mesh *shape = new Mesh(name);

    shape->SetDrawMode(fill ? GL_TRIANGLE_FAN : GL_LINE_LOOP);
    shape->InitFromData(vertices, indices);

    return shape;
}

Mesh *object2d::CreateCircle(
    const std::string name,
    glm::vec2 corner,
    float radius,
    int segments,
    const color::Color &color,
    bool fill
) {
    std::vector<VertexFormat> vertices {
        VertexFormat(TO_3D(corner), color.to_vec3()),
    };

    std::vector<unsigned int> indices {};

    if (fill) {
        indices.push_back(0);
    }

    for (int i = 0; i < segments; i++) {
        float angle = 2.0f * object2d::PI_VAL * i / segments;
        glm::vec2 pos(radius * cos(angle), radius * sin(angle));
        vertices.push_back(VertexFormat(TO_3D(corner) + TO_3D(pos), color.to_vec3()));
    }
    object2d::LEVEL += 0.1f;

    for (int i = 1; i <= segments; i++) {
        indices.push_back(i);
    }

    indices.push_back(1);

    Mesh *shape = new Mesh(name);

    shape->SetDrawMode(fill ? GL_TRIANGLE_FAN : GL_LINE_LOOP);
    shape->InitFromData(vertices, indices);

    return shape;
}

Mesh *object2d::CreateHexagon(
    const std::string name,
    glm::vec2 corner,
    float length,
    const color::Color &color,
    bool fill
) {
    return object2d::CreateCircle(name, corner, length, 6, color, fill);
}

Mesh *object2d::CreateHexagon(
    const std::string name,
    glm::vec2 corner,
    float length,
    const std::array<color::Color, 6> &color,
    bool fill
) {
    return object2d::CreateCircle(name, corner, length, 6, std::vector<color::Color>(color.begin(), color.end()), fill);
}
