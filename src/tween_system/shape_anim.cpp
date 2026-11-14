#include "shape_anim.h"

glm::mat3 shape_anim::anim_matrix(const ShapeAnim &a, glm::vec2 c) {
    return transform2d::Translate(a.offset.x, a.offset.y)
         * transform2d::Translate(c.x, c.y)
         * transform2d::Rotate(a.rotation)
         * transform2d::Scale(a.scale, a.scale)
         * transform2d::Translate(-c.x, -c.y);
}
