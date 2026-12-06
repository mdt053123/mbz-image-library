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

        /**
         * @brief default constructor, empty image with no pixels
         */
        image() = default;

        /**
         * @brief main constructor for an image based on width, height, pixel data
         * 
         * @param width the width of the image
         * @param height the height of the image
         * @param pixel_data a vector containing the pixels forming the image
         */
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

        /**
         * @brief a constructor to form an image from an image_view
         * 
         * @param iv the image_view being used to construct the image
         * 
         * @note explicit to prevent implicit constructions
         */
        explicit image(image_view<PixelType> iv) {
            for (int y = 0; y < iv.height(); y++) {
                for (int x = 0; x < iv.width(); x++) {
                    pixels_.push_back(*(iv.data() + x + y * iv.stride()));
                }
            }

            width_ = iv.width();
            height_ = iv.height();
        }

        /**
         * @brief returns the width of the image
         */
        int width() const noexcept {
            return width_;
        }

        /**
         * @brief returns the height of the image
         */
        int height() const noexcept {
            return height_;
        }

        /**
         * @brief returns the stride of the image, equivalent to width
         */
        int stride() const noexcept {
            return width_;
        }

        /**
         * @brief returns a (mutable) pointer to the first pixel in the image
         */
        PixelType* data() noexcept {
            return pixels_.data();
        }

        /**
         * @brief returns a (const, immutable) pointer to the first pixel in the image
         */
        const PixelType* data() const noexcept {
            return pixels_.data();
        }

        /**
         * @brief returns a (mutable) reference to the pixel at (x, y)
         * 
         * @param x the x coordinate of the requested pixel
         * @param y the y coordinate of the requested pixel
         */
        PixelType& at(int x, int y) {
            if (x < 0 || y < 0 || x >= width_ || y >= height_) {
                throw std::out_of_range("position is out of bounds");
            }

            return pixels_[x + y * width_];
        }

        /**
         * @brief returns a (const, immutable) reference to the pixel at (x, y)
         * 
         * @param x the x coordinate of the requested pixel
         * @param y the y coordinate of the requested pixel
         */
        const PixelType& at(int x, int y) const {
            if (x < 0 || y < 0 || x >= width_ || y >= height_) {
                throw std::out_of_range("position is out of bounds");
            }

            return pixels_[x + y * width_];
        }


        /**
         * @brief returns a view to the current image
         */
        image_view<PixelType> view() const {
            return image_view(*this);
        }


    private:
        std::vector<PixelType> pixels_;
        
        int width_ {0};
        int height_ {0};
    };
}