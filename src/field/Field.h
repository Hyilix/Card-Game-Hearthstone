#pragma once

#include <string>
#include <vector>

#include "core/gpu/mesh.h"

#include "cards/Card.h"
#include "render/color/Color.h"
#include "object2d/object2d.h"

class Field {
    public:
        Field();
        ~Field();

        std::vector<Card *> get_cards();
        Mesh *get_shape();

        Mesh *create_shape(const std::string name, float length, float height);

    private:
        std::vector<Card *> cards;

        // Information about the shape used
        Mesh *shape = nullptr;

        std::string name = "";
        float length = 0;
        float height = 0;
};
