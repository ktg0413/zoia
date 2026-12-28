#pragma once

#include <vector>
#include "component.hpp"
#include "rgb.hpp"

namespace bfs {
    std::vector<Component> pixel(
        const std::vector<RGB>& pixels,
        int width,
        int height,
        int radius = 3,
        int threshold = 100
    );

    std::vector<Component> distance(
        const std::vector<Component>& components,
        double maxDistance = 300.0
    );
}