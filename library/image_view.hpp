#pragma once
#include <stdexcept>
#include "image_concepts.hpp"

namespace mbz {
    template <Pixel PixelType> class image;
    
    /**
     * @brief a class that describes image views with direct memory access
     * 
     * @details functions similar to std::string_view, and can access the pixels stored by
     * another image in memory; must not outlive the real image it is based on
     * 
     * @tparam PixelType the type of pixel stored
     */
    template <Pixel PixelType>
    class image_view {
    public:
        using pixel_type = PixelType;
        
        /**
         * @brief default constructor, empty image view with no pixels
         */
        image_view() = default;

        /**
         * @brief main constructor based on properties of a real image (i.e. the first pixel)
         * 
         * @param width the width of the view
         * @param height the height of the view
         * @param stride the stride of the original image (equivalent to the original's width)
         * @param data a pointer to the first pixel of the view, stored in the original image
         */
        image_view(int width, int height, int stride, const PixelType* data) {
            if (width < 0 || height < 0 || (width == 0) != (height == 0) || stride < width) {
                throw std::invalid_argument("invalid image dimensions");
            }

            width_ = width;
            height_ = height;
            stride_ = stride;
            data_ = data;
        }

        /**
         * @brief a constructor based on a real image
         * 
         * @param img a real image
         */
        image_view(const image<PixelType>& img) {
            width_ = img.width();
            height_ = img.height();
            stride_ = img.stride();
            data_ = img.data();
        }

        /**
         * @brief accessor for the width of the view
         * 
         * @returns the stored width
         */
        int width() const noexcept {
            return width_;
        }

        /**
         * @brief accessor for the height of the view
         * 
         * @returns the stored height
         */
        int height() const noexcept {
            return height_;
        }

        /**
         * @brief accessor for the stride of the view/original image
         * 
         * @returns the stored stride
         */
        int stride() const noexcept {
            return stride_;
        }

        /**
         * @brief accessor for a pointer to the first pixel in the view
         * 
         * @returns the stored pointer
         * @note this pixel is stored in the original image
         */
        const PixelType* data() const noexcept {
            return data_;
        }

        /**
         * @brief gives a const reference to the pixel at position (x, y) in the original image
         * 
         * @param x the x coordinate of the pixel
         * @param y the y coordinate of the pixel
         * 
         * @returns the const reference, or throws if out of bounds
         */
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