// components.hpp - finding the separate objects (grains, stones, dust) in a photo.
#pragma once

#include <vector>

#include "trayscan/image.hpp"

namespace trayscan {

// Rule G2: a pixel belongs to an object when r + g + b >= 240.
bool is_object(const Rgb& p);

struct Labels {
    int width = 0;
    int height = 0;
    int count = 0;         // number of components found
    std::vector<int> id;   // one entry per pixel: -1 for background, otherwise 0 .. count-1

    int at(int x, int y) const { return id[static_cast<std::size_t>(y) * width + x]; }
};

// Rule G3: groups object pixels into connected components and numbers them
// in raster order (the component whose first pixel comes first, reading rows
// top to bottom and each row left to right, gets id 0).
Labels label_components(const Image& img);

}  // namespace trayscan
