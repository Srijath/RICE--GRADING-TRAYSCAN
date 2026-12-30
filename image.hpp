// image.hpp - reading TrayScan photos (binary PPM files).
#pragma once

#include <cstdint>
#include <istream>
#include <map>
#include <string>
#include <vector>

namespace trayscan {

struct Rgb {
    std::uint8_t r = 0;
    std::uint8_t g = 0;
    std::uint8_t b = 0;
};
static_assert(sizeof(Rgb) == 3, "Rgb must be exactly 3 bytes");

struct Image {
    int width = 0;
    int height = 0;
    std::vector<Rgb> pixels;            // row by row, top row first, left to right
    std::vector<std::string> comments;  // header comment lines, without the leading '#'

    const Rgb& at(int x, int y) const { return pixels[static_cast<std::size_t>(y) * width + x]; }
    Rgb& at(int x, int y) { return pixels[static_cast<std::size_t>(y) * width + x]; }
};

// Reads a binary PPM image (magic "P6", maxval 255). See GRADING-SPEC.md, rule G1.
// Throws std::runtime_error with a short message if the data is not a valid image.
Image parse_ppm(std::istream& in);

// Opens the file in binary mode and calls parse_ppm.
Image read_ppm(const std::string& path);

// Collects every key=value word found in the header comments.
// "# TRAYSCAN sample=RS-1041 scale_px_per_mm=5.00" gives {"sample": "RS-1041", "scale_px_per_mm": "5.00"}.
std::map<std::string, std::string> header_fields(const Image& img);

}  // namespace trayscan
