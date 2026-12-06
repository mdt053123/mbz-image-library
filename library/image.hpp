#pragma once
#include <vector>
#include <stdexcept>
#include "image_view.hpp"
#include "image_concepts.hpp"

namespace mbz {
    template <Pixel PixelType>
    class image {
    public:
        using pixel_type = PixelType;

        /** Default constructor with no pixels and 0 width and height. */
        image() = default;

        /** Constructor that takes in width, height and pixels as parameters */
        image(int width, int height, std::vector<PixelType> pixel_data) {
            if (width < 0 || height < 0 || (width == 0) != (height == 0)) {
                throw std::invalid_argument("invalid image dimensions");
            }
            if (pixel_data.size() != static_cast<std::size_t>(width) * static_cast<std::size_t>(height)) {
                throw std::invalid_argument("pixel count does not match image dimensions");
            }
            width_ = width;
            height_ = height;
            pixels_ = std::move(pixel_data);
        }

        explicit image(image_view<PixelType> iv) {
            for (int y = 0; y < iv.height(); y++) {
                for (int x = 0; x < iv.width(); x++) {
                    pixels_.push_back(*(iv.data() + x + y * iv.stride()));
                }
            }

            width_ = iv.width();
            height_ = iv.height();
        }

        int width() const noexcept {
            return width_;
        }

        int height() const noexcept {
            return height_;
        }

        int stride() const noexcept {
            return width_;
        }

        PixelType* data() noexcept {
            return pixels_.data();
        }

        const PixelType* data() const noexcept {
            return pixels_.data();
        }

        PixelType& at(int x, int y) {
            if (x < 0 || y < 0 || x >= width_ || y >= height_) {
                throw std::out_of_range("position is out of bounds");
            }

            return pixels_[x + y * width_];
        }

        const PixelType& at(int x, int y) const {
            if (x < 0 || y < 0 || x >= width_ || y >= height_) {
                throw std::out_of_range("position is out of bounds");
            }

            return pixels_[x + y * width_];
        }

        image_view<PixelType> view() const {
            return image_view(width_, height_, stride(), data());
        }


    private:
        std::vector<PixelType> pixels_;
        
        int width_ {0};
        int height_ {0};
    };
}