#pragma once

#include <utility>
#include <type_traits>
#include "image.hpp"
#include "image_view.hpp"
#include "pixel.hpp"
#include "color_change.hpp"

namespace mbz {

    template <ReadableImage ImageType>
    class lazy_crop {
    public:
        using pixel_type = typename ImageType::pixel_type;

        lazy_crop() = default;

        lazy_crop(ImageType img, int x, int y, int width, int height) {
            if (width < 0 || height < 0 || (width == 0) != (height == 0)) {
                throw std::invalid_argument("invalid image dimensions");
            } else if (x < 0 || y < 0 || width > img.width() - x || height > img.height() - y) {
                throw std::out_of_range("position is out of bounds");
            }

            img_ = std::move(img);
            width_ = width;
            height_ = height;
            x_ = x;
            y_ = y;
        }

        int width() const noexcept {
            return width_;
        }

        int height() const noexcept {
            return height_;
        }

        pixel_type at(int x, int y) const {
            if (x < 0 || y < 0 || x >= width_ || y >= height_) {
                throw std::out_of_range("position is out of bounds");
            }

            return img_.at(x + x_, y + y_);
        }

    private:
        ImageType img_;
        int x_ {0};
        int y_ {0};
        int width_ {0};
        int height_ {0};
    };


    struct crop_adaptor {
        int x;
        int y;
        int width;
        int height;

        template <typename ImageType> requires ReadableImage<std::remove_cvref_t<ImageType>>
        auto operator()(ImageType&& img) const {
            return lazy_crop(std::forward<ImageType>(img), x, y, width, height);
        }
    };

    template <ReadableImage ImageType> requires std::same_as<typename ImageType::pixel_type, rgb_pixel<std::uint8_t>>
    class lazy_to_gray {
    public:
        using pixel_type = gray_pixel<std::uint8_t>;

        lazy_to_gray() = default;

        lazy_to_gray(ImageType img, conversion_standards standard) {
            img_ = std::move(img);
            width_ = img_.width();
            height_ = img_.height();
            standard_ = standard;
        }

        int width() const noexcept {
            return width_;
        }

        int height() const noexcept {
            return height_;
        }

        pixel_type at(int x, int y) const {
            const typename ImageType::pixel_type pix = img_.at(x, y);

            int red = pix.r;
            int green = pix.g;
            int blue = pix.b;

            std::uint8_t gray_scaled_value = 0;

            switch(standard_){
                case conversion_standards::luma_601:
                    // algorithm from https://en.wikipedia.org/wiki/YCbCr#ITU-R_BT.601_conversion
                    gray_scaled_value = static_cast<std::uint8_t>(std::round((0.299 * red) + (0.587*green) + (0.114*blue)));
                    break;

                case conversion_standards::luma_709:
                    // algorithm from https://en.wikipedia.org/wiki/YCbCr#ITU-R_BT.709_conversion
                    gray_scaled_value = static_cast<std::uint8_t>(std::round((0.2126 * red) + (0.7152*green) + (0.0722*blue)));
                    break;

                case conversion_standards::average:
                    // algorithm from https://www.dream3d.io/nx_reference_manual/html/SimplnxCore/ConvertColorToGrayScaleFilter.html
                    gray_scaled_value = static_cast<std::uint8_t>(std::round((red + green + blue) /3.0));
                    break;

                case conversion_standards::lightness:
                    gray_scaled_value = static_cast<std::uint8_t>((std::max(red, std::max(green, blue)) + std::min(red, std::min(green, blue)))/2);
                    break;
            }

            gray_pixel<std::uint8_t> result {gray_scaled_value};

            return result;
        }

    private:
        ImageType img_;
        int width_ {0};
        int height_ {0};
        conversion_standards standard_ {conversion_standards::luma_601};
    };

    struct to_gray_adaptor {
        conversion_standards standard;

        template <typename ImageType> requires ReadableImage<std::remove_cvref_t<ImageType>> &&
        std::same_as<typename std::remove_cvref_t<ImageType>::pixel_type, rgb_pixel<std::uint8_t>>
        auto operator()(ImageType&& img) const {
            return lazy_to_gray(std::forward<ImageType>(img), standard);
        }
    };

    template <typename ImageType, typename Adaptor> requires ReadableImage<std::remove_cvref_t<ImageType>>
    auto operator|(ImageType&& img, Adaptor a) {
        return a(std::forward<ImageType>(img));
    }

    inline crop_adaptor crop(int x, int y, int width, int height) {
        return crop_adaptor {x, y, width, height};
    }

    inline to_gray_adaptor to_gray(conversion_standards standard) {
        return to_gray_adaptor {standard};
    }
}