#pragma once
#include <stdexcept>
#include "image_view.hpp"

namespace mbz {
    template <typename PixelType>
    image_view<PixelType> crop(image_view<PixelType> iv, int x, int y, int width, int height) {
        if (width < 0 || height < 0 || (width == 0) != (height == 0)) {
            throw std::invalid_argument("invalid image dimensions");
        } else if (x < 0 || y < 0 || x + width > iv.width() || y + height > iv.height()) {
            throw std::out_of_range("position is out of bounds");
        }

        return image_view<PixelType> {width, height, iv.stride(), 
            iv.data() + x + y * iv.stride()};
    }
}