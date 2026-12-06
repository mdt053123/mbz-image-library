#pragma once
#include "pixel.hpp"
#include "image.hpp"
#include <string_view>
#include <cstdint>

namespace mbz {
    enum class supported_file_type {
        png,
        jpg,
        bmp,
        tga
    };

    image<rgb_pixel<std::uint8_t>> load_rgb_image(std::string_view filename);
    image<gray_pixel<std::uint8_t>> load_gray_image(std::string_view filename);
    void write_rgb_image(image_view<rgb_pixel<std::uint8_t>> img, std::string_view filename, supported_file_type file_type, int jpeg_quality = 0);
    void write_gray_image(image_view<gray_pixel<std::uint8_t>> img, std::string_view filename, supported_file_type file_type, int jpeg_quality = 0);
}