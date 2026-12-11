#pragma once
#include <stdexcept>
#include "image_view.hpp"
#include "image_concepts.hpp"

namespace mbz {
    /**
     * @brief crops an image or image_view starting at (x, y) given width, height
     * 
     * @tparam ImageType the type of the image/image_view
     * @tparam PixelType the type of pixels the image/image_view uses
     * 
     * @param img a StridableImage (image or image_view) to be cropped
     * @param x the horizontal starting position of the crop
     * @param y the verticle starting position of the crop
     * @param width the width of the crop
     * @param height the height of the crop
     * 
     * @returns an image_view describing the cropped image
     * 
     * @note view constructed must not outlive the image if a named image is used
     */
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