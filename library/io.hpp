#pragma once

#include "pixel.hpp"
#include "image.hpp"
#include <string_view>

image<rgb_pixel> load_rgb_image(std::string_view filename);
image<gray_pixel> load_gray_image(std::string_view filename);
