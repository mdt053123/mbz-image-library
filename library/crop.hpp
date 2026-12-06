#pragma once
#include <stdexcept>
#include "image_view.hpp"
#include "image_concepts.hpp"

namespace mbz {
    template <Pixel PixelType, template <typename> typename ImageType> requires StridedImage<ImageType<PixelType>>
    image_view<PixelType> crop(const ImageType<PixelType>& img, int x, int y, int width, int height) {
        if (width < 0 || height < 0 || (width == 0) != (height == 0)) {
            throw std::invalid_argument("invalid image dimensions");
        } else if (x < 0 || y < 0 || width > img.width() - x || height > img.height() - y) {
            throw std::out_of_range("position is out of bounds");
        }

        return image_view<PixelType> {width, height, img.stride(), 
            img.data() + x + y * img.stride()};
    }
}