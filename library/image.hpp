#pragma once
#include <vector>
#include <stdexcept>
#include "image_view.hpp"
#include "image_concepts.hpp"

namespace mbz {
    /**
     * @brief a class that describes images built with std::vector
     * 
     * @details contains std::vector<PixelType> of pixels, dimensions width, height,
     * and several accessor, mutator functions.
     * 
     * @tparam PixelType the type of pixel stored
     */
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

            pixels_.reserve(width * height);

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
            pixels_.reserve(iv.width() * iv.height());
            for (int y = 0; y < iv.height(); y++) {
                for (int x = 0; x < iv.width(); x++) {
                    pixels_.push_back(*(iv.data() + x + y * iv.stride()));
                }
            }

            width_ = iv.width();
            height_ = iv.height();
        }

        /**
         * @brief a constructor to form an image from a ReadableImage
         * 
         * @tparam ImageType the image type (must be ReadableImage)
         * 
         * @param img the image object
         */
        template <ReadableImage ImageType> requires std::same_as<typename ImageType::pixel_type, PixelType>
        explicit image(const ImageType& img) {
            pixels_.reserve(img.width() * img.height());
            for (int y = 0; y < img.height(); y++) {
                for (int x = 0; x < img.width(); x++) {
                    pixels_.push_back(img.at(x, y));
                }
            }

            width_ = img.width();
            height_ = img.height();
        }

        /**
         * @brief accessor for the width of the image
         * 
         * @returns the stored width
         */
        int width() const noexcept {
            return width_;
        }

        /**
         * @brief accessor for the height of the image
         * 
         * @returns the stored height
         */
        int height() const noexcept {
            return height_;
        }

        /**
         * @brief accessor for the stride of the image, equivalent to width
         * 
         * @returns the computed stride (the stored width)
         */
        int stride() const noexcept {
            return width_;
        }

        /**
         * @brief accessor for a (mutable) pointer to the first pixel in the image
         * 
         * @returns the pointer to the first pixel
         */
        PixelType* data() noexcept {
            return pixels_.data();
        }

        /**
         * @brief accessor for a (const, immutable) pointer to the first pixel in the image
         * 
         * @returns the (const) pointer to the first pixel
         */
        const PixelType* data() const noexcept {
            return pixels_.data();
        }

        /**
         * @brief gives a (mutable) reference to the pixel at (x, y)
         * 
         * @param x the x coordinate of the requested pixel
         * @param y the y coordinate of the requested pixel
         * 
         * @returns the reference, or throws if (x, y) out of bounds
         */
        PixelType& at(int x, int y) {
            if (x < 0 || y < 0 || x >= width_ || y >= height_) {
                throw std::out_of_range("position is out of bounds");
            }

            return pixels_[x + y * width_];
        }

        /**
         * @brief gives a (const, immutable) reference to the pixel at (x, y)
         * 
         * @param x the x coordinate of the requested pixel
         * @param y the y coordinate of the requested pixel
         * 
         * @returns the const reference, or throws if (x, y) out of bounds
         */
        const PixelType& at(int x, int y) const {
            if (x < 0 || y < 0 || x >= width_ || y >= height_) {
                throw std::out_of_range("position is out of bounds");
            }

            return pixels_[x + y * width_];
        }


        /**
         * @brief constructs a view of the current image
         * 
         * @returns an image_view object pointing to the data stored in the current image
         * 
         * @note this must not outlive its image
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