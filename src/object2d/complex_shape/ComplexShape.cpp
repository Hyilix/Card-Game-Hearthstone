#include "ComplexShape.h"
#include "transform2D.h"

ComplexShape::ComplexShape() {

}

ComplexShape::~ComplexShape() {

}

const std::vector<ComplexShape::Part> &ComplexShape::get_parts() const {
    return parts;
}

// Add a new mesh to the shape
// If there is another mesh with the same id inside, discard the new one
bool ComplexShape::add_mesh(Mesh *mesh) {
    auto name = mesh->GetMeshID();

    // for (Part &p : parts) {
    //     if (p.mesh->GetMeshID() == name) {
    //         return false;
    //     }
    // }

    parts.push_back({ mesh, transform2d::Translate(corner.x, corner.y), color::RED, false });

    return true;
}

glm::mat3 ComplexShape::group_matrix() const {
    return transform2d::Translate(corner.x, corner.y) *
           transform2d::Rotate(rotation) *
           transform2d::Scale(scale.x, scale.y);
}

std::vector<Mesh *> ComplexShape::get_meshes() {
    std::vector <Mesh *> meshes;

    for (Part p : parts) {
        meshes.push_back(p.mesh);
    }

    return meshes;
}

void ComplexShape::move_by(glm::vec2 amount) {
    corner += amount;
}

void ComplexShape::rotate_by(float amount) {
    rotation += amount;
}

void ComplexShape::scale_by(glm::vec2 amount) {
    scale += amount;
}

void ComplexShape::move_at(glm::vec2 amount) {
    corner = amount;
}

void ComplexShape::rotate_at(float amount) {
    rotation = amount;
}

void ComplexShape::scale_at(glm::vec2 amount) {
    scale = amount;
}

void ComplexShape::flash_color(color::Color col) {
    for (Part &p : parts) {
        p.flash_color = col;
    }
}

void ComplexShape::flash(bool val) {
    for (Part &p : parts) {
        p.flash = val;
    }
}

glm::vec2 ComplexShape::get_corner() {
    return corner;
}
