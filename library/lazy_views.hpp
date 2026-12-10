#pragma once

#include <utility>
#include <vector>
#include <type_traits>
#include "image.hpp"
#include "image_view.hpp"
#include "pixel.hpp"
#include "color_change.hpp"
#include "convolve.hpp"
#include "resize.hpp"
#include "filter.hpp"

/*
General Attributions (Tutorials, Information I Read): 
https://www.knowledgegate.ai/blog/c20-ranges-and-views-build-lazy-data-pipelines
https://www.boost.org/doc/libs/develop/doc/html/boost_stlinterfaces/tutorial__view_adaptors.html

Thanks also to TA Alex Xu for the suggestion to implement lazy, composable views
*/
namespace mbz {

    /**
     * @brief lazy_crop computes crops pixel by pixel, rather than the entire crop at once
     * 
     * @tparam ImageType the type of the image, must be ReadableImage
     */
    template <ReadableImage ImageType>
    class lazy_crop {
    public:
        using pixel_type = typename ImageType::pixel_type;

        /**
         * @brief default constructor, constructs empty lazy_crop view
         */
        lazy_crop() = default;

        /**
         * @brief constructs a lazy_crop view, using image contents, crop dimensions
         * 
         * @param img the image to be cropped
         * @param x the starting x pos. of the crop
         * @param y the starting y pos. of the crop
         * @param width the width of the crop
         * @param height the height of the crop
         */
        lazy_crop(ImageType img, int x, int y, int width, int height) : img_(std::move(img)) {
            if (width < 0 || height < 0 || (width == 0) != (height == 0)) {
                throw std::invalid_argument("invalid image dimensions");
            } else if (x < 0 || y < 0 || width > img_.width() - x || height > img_.height() - y) {
                throw std::out_of_range("position is out of bounds");
            }

            width_ = width;
            height_ = height;
            x_ = x;
            y_ = y;
        }

        /**
         * @brief retrieves width of the crop
         * 
         * @returns width of the crop
         */
        int width() const noexcept {
            return width_;
        }

        /**
         * @brief retrieves height of the crop
         * 
         * @returns height of the crop
         */
        int height() const noexcept {
            return height_;
        }

        /**
         * @brief computes the pixel at (x, y) in the crop
         * 
         * @returns the pixel at (x, y) in the crop
         */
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

        lazy_to_gray(ImageType img, conversion_standards standard) : img_(std::move(img)) {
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

    template <ReadableImage ImageType>
    class lazy_resize {
    public:
        using pixel_type = typename ImageType::pixel_type;

        lazy_resize() = default;

        lazy_resize(ImageType img, int width, int height) : img_(std::move(img)) {
            if (width <= 0 || height <= 0) {
                throw std::invalid_argument("invalid image dimensions");
            }

            if (img_.width() == 0) {
                throw std::invalid_argument("cannot resize an empty image");
            }

            width_ = width;
            height_ = height;

            const double scale_x = static_cast<double>(img_.width()) / width_;
            const double scale_y = static_cast<double>(img_.height()) / height_;

            //Compute each column's and each row's sample 
            cols_.resize(static_cast<std::size_t>(width_));
            rows_.resize(static_cast<std::size_t>(height_));

            for (int x = 0; x < width_; x++) {
                cols_[x] = make_axis_sample((x + 0.5) * scale_x - 0.5, img_.width(), bilinear_border::clamp);
            }

            for (int y = 0; y < height_; y++) {
                rows_[y] = make_axis_sample((y + 0.5) * scale_y - 0.5, img_.height(), bilinear_border::clamp);
            }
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

            static_assert(is_flat_pixel<pixel_type>);

            auto sx = cols_[x];
            auto sy = rows_[y];

            auto tl = img_.at(sx.low, sy.low);
            auto tr = img_.at(sx.high, sy.low);
            auto bl = img_.at(sx.low, sy.high);
            auto br = img_.at(sx.high, sy.high);

            pixel_type output {};

            using channel_type = typename pixel_type::channel_type;

            channel_type* dst = reinterpret_cast<channel_type*>(&output);

            const channel_type* tlc = reinterpret_cast<channel_type*>(&tl);
            const channel_type* trc = reinterpret_cast<channel_type*>(&tr);
            const channel_type* blc = reinterpret_cast<channel_type*>(&bl);
            const channel_type* brc = reinterpret_cast<channel_type*>(&br);

            auto a = sx.t;
            auto b = sy.t;

            for (int c = 0; c < pixel_type::channel_count; c++)
            {
                const float top_left = static_cast<float>(tlc[c]);
                const float top_right = static_cast<float>(trc[c]);
                const float bottom_left = static_cast<float>(blc[c]);
                const float bottom_right = static_cast<float>(brc[c]);

                const float top = a * top_right + (-top_left * a + top_left);
                const float bottom = a * bottom_right + (-bottom_left * a + bottom_left);
                dst[c] = from_float<channel_type>(b * bottom + (-top * b + top));
            }

            return output;
        }

    private:
        ImageType img_;
        int width_ {0};
        int height_ {0};
        std::vector<axis_sample> rows_;
        std::vector<axis_sample> cols_;
    };

    struct resize_adaptor {
        int width;
        int height;

        template <typename ImageType> requires ReadableImage<std::remove_cvref_t<ImageType>>
        auto operator()(ImageType&& img) const {
            return lazy_resize(std::forward<ImageType>(img), width, height);
        }
    };

    template <ReadableImage ImageType>
    class lazy_convolve {
    public:
        using pixel_type = typename ImageType::pixel_type;

        lazy_convolve() = default;

        lazy_convolve(ImageType img, const kernel_2d& kernel) : img_(std::move(img)), kernel_(kernel) {
            width_ = img_.width();
            height_ = img_.height();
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

            static_assert(is_flat_pixel<pixel_type>);

            using channel_type = typename pixel_type::channel_type;
            constexpr int channel_count = pixel_type::channel_count;

            const int k_width = kernel_.width();
            const int k_height = kernel_.height();
            const int radius_x = k_width / 2;
            const int radius_y = k_height / 2;

            pixel_type output {};

            float sum[channel_count] = {0.f};

            for (int ky = 0; ky < k_height; ky++) {
                for (int kx = 0; kx < k_width; kx++) {
                    auto sx = std::clamp(x + kx - radius_x, 0, width_ - 1);
                    auto sy = std::clamp(y + ky - radius_y, 0, height_ - 1);

                    auto p = img_.at(sx, sy);
                    const channel_type* pc = reinterpret_cast<channel_type*>(&p);

                    for (int c = 0; c < channel_count; c++) {
                        sum[c] += kernel_.at(kx, ky) * pc[c];
                    }
                }
            }

            channel_type* dst = reinterpret_cast<channel_type*>(&output);

            for (int c = 0; c < channel_count; c++) {
                dst[c] = from_float<channel_type>(sum[c]);
            }

            return output;
        }
    private:
        ImageType img_;
        int width_ {0};
        int height_ {0};
        kernel_2d kernel_;
    };

    struct convolve_adaptor {
        kernel_2d kernel;

        template <typename ImageType> requires ReadableImage<std::remove_cvref_t<ImageType>>
        auto operator()(ImageType&& img) const {
            return lazy_convolve(std::forward<ImageType>(img), kernel);
        }
    };


    template <typename ImageType, typename Adaptor> requires ReadableImage<std::remove_cvref_t<ImageType>>
    auto operator|(ImageType&& img, Adaptor a) {
        if constexpr (std::is_lvalue_reference_v<ImageType> && WritableImage<std::remove_cvref_t<ImageType>>) {
            return a(img.view());
        } else {
            return a(std::forward<ImageType>(img));
        }
    }

    inline crop_adaptor crop(int x, int y, int width, int height) {
        return crop_adaptor {x, y, width, height};
    }

    inline to_gray_adaptor to_gray(conversion_standards standard) {
        return to_gray_adaptor {standard};
    }

    inline resize_adaptor resize(int width, int height) {
        return resize_adaptor {width, height};
    }

    inline convolve_adaptor convolve(const kernel_2d& kernel) {
        return convolve_adaptor {kernel};
    }
}