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

    for (Part &p : parts) {
        if (p.mesh->GetMeshID() == name) {
            return false;
        }
    }

    parts.push_back({ mesh, transform2d::Translate(corner.x, corner.y) });

    return true;
}

glm::mat3 ComplexShape::group_matrix() const {
    return transform2d::Translate(corner.x, corner.y) *
           transform2d::Rotate(rotation) *
           transform2d::Scale(scale.x, scale.y);
}
