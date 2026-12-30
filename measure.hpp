// measure.hpp - size, position, shape and colour of every component.
#pragma once

#include <vector>

#include "trayscan/components.hpp"
#include "trayscan/image.hpp"

namespace trayscan {

struct Blob {
    int id = 0;
    int area = 0;               // number of pixels
    double cx = 0, cy = 0;      // centroid in pixels
    double mean_r = 0, mean_g = 0, mean_b = 0;
    double length_px = 0;       // rule G4: 4 * sqrt(larger eigenvalue)
    double width_px = 0;        // rule G4: 4 * sqrt(smaller eigenvalue)
    bool touches_border = false;
};

// Rule G4. Returns one Blob per component, in id order (blobs[i].id == i).
std::vector<Blob> measure_blobs(const Image& img, const Labels& labels);

}  // namespace trayscan
