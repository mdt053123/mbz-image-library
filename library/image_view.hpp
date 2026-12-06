#pragma once
#include <stdexcept>
#include "image_concepts.hpp"

namespace mbz {
    template <Pixel PixelType>
    class image_view {
    public:
        using pixel_type = PixelType;
        
        image_view() = default;

        image_view(int width, int height, int stride, const PixelType* data) {
            if (width < 0 || height < 0 || (width == 0) != (height == 0) || stride < width) {
                throw std::invalid_argument("invalid image dimensions");
            }

            width_ = width;
            height_ = height;
            stride_ = stride;
            data_ = data;
        }

        int width() const noexcept {
            return width_;
        }

        int height() const noexcept {
            return height_;
        }

        int stride() const noexcept {
            return stride_;
        }

        const PixelType* data() const noexcept {
            return data_;
        }

        const PixelType& at(int x, int y) const {
            if (x < 0 || y < 0 || x >= width_ || y >= height_) {
                throw std::out_of_range("position is out of bounds");
            }

            return *(data_ + x + y * stride_);
        }

    private:
        const PixelType* data_ {nullptr};
        
        int width_ {0};
        int height_ {0};
        int stride_ {0};
    };
}