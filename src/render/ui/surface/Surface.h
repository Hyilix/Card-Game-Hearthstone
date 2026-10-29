#pragma once

#include <vector>

#include "render/ui/button/Button.h"

class Surface {
    public:
        Surface();
        ~Surface();

    private:
        std::vector<Button *> buttons;
};
