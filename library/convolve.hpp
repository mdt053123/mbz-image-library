/* Microsoft Copilot search summary was used as a reference while developing this algorithm.
Additional references used: https://www.lenovo.com/us/en/glossary/convolution/?orgRef=https%253A%252F%252Fwww.bing.com%252F
*/

#pragma once
#include <algorithm>
#include <cstddef>
#include <vector>
#include <stdexcept>
#include <utility>
#include "filter.hpp"
#include "image.hpp"
#include "image_concepts.hpp"
#include "image_view.hpp"

namespace mbz
{
    /**
    @brief a 2D filter kernel of float weights stored in row-major order.
    @details weight (x,y) is stored at index y * width + x. The kernel's centre is at (width / 2, height / 2).
    Weights are used as given and are not normalized. For a blur that keeps overall brightness, make the weights sum to 1.
    */
    class kernel_2d
    {
    public:
        /**
        @brief makes a kernel from its dimensions and weights.
        @param width number of kernel columns, its value must be a positive integer.
        @param height number of kernel rows, its value must be a positive integer.
        @param weights width * height weights in row-major order.
        @throws std::invalid_argument if width or height is not a positive integer, or if weights.size() != width * height.
        */
        kernel_2d(int width, int height, std::vector<float> weights)
        {
            if (width <= 0 || height <= 0)
            {
                throw std::invalid_argument("kernel dimensions must be positive.");
            }
            if (weights.size() != static_cast<std::size_t>(width) * static_cast<std::size_t>(height))
            {
                throw std::invalid_argument("weight count does not match kernel dimensions");
            }
            width_ = width;
            height_ = height;
            weights_ = std::move(weights);
        }

        /** @brief number of kernel columns (horizontal size).  */
        int width() const noexcept { return width_; };

        /** @brief number of kernel rows (vertical size). */
        int height() const noexcept { return height_;}
        
        /** 
        @brief raw pointer to the row-major weights.
        @returns pointer to width() * height() floats; valid as long as the kernel object exists.
        */
        const float* data() const noexcept { return weights_.data(); }

        /**
        @brief bounds-checked weight lookup.
        @param x horizontal index (kernel column), in [0, width() - 1].
        @param y vertical index (kernel row), in [0, height() - 1].
        @throws std::out_of_range if (x,y) is outside the kernel.
        @returns the weight at (x, y).
        */
        float at(int x, int y) const
        {
            if (x < 0 || y < 0 || x >= width_ || y >= height_)
            {
                throw std::out_of_range("kernel position is out of bounds");
            }
            return weights_[static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) + static_cast<std::size_t>(x)];
        }


    private:
        std::vector<float> weights_; ///< weights in row-major order, width_ * height_ entries.
        int width_ {0};              ///< number of kernel columns.
        int height_ {0};             ///< number of kernel rows.
    };


    /**
    @brief applies a 2D kernel to an image, using a clamp border (edge pixels are repeated).
    @details each output pixel is the weighted sum of the source pixels under the kernel, done separately for each channel.
    Because the kernel is applied without flipping, this is strictly cross-correlation. For symmetric kernels (e.g. box, Gaussian) the result is the same.
    @tparam ImageType any type that satisfies StridedImage. Its channel type must be floating point or an integer of at most 16 bits.
    @param img the source image.
    @param kernel the filter kernel (weights to apply).
    @returns a new image with the same width, height and pixel type as img. An empty img returns an empty result.
    */
    template <StridedImage ImageType>
    image<typename ImageType::pixel_type> convolve(const ImageType& img, const kernel_2d& kernel)
    {
        using pixel_type = typename ImageType::pixel_type;
        using channel_type = typename pixel_type::channel_type;
        constexpr int channel_count = pixel_type::channel_count;

        const image_view<pixel_type> src = to_view(img);
        const int width = src.width();
        const int height = src.height();
        if (width == 0 || height == 0) return image<pixel_type>{};

        const int k_width = kernel.width();
        const int k_height = kernel.height();
        const int radius_x = k_width / 2;
        const int radius_y = k_height / 2;
        const std::size_t padded_row = static_cast<std::size_t>(width + 2 * radius_x) * channel_count;
        const std::size_t out_row = static_cast<std::size_t>(width) * channel_count;

        ///< padded column reads source column
        std::vector<int> x_source(static_cast<std::size_t>(width + 2 * radius_x));
        for (std::size_t padded_x = 0; padded_x < x_source.size(); ++padded_x)
        {
            x_source[padded_x] = std::clamp(static_cast<int>(padded_x) - radius_x, 0, width - 1);
        }

        ///< Ring buffer
        std::vector<float> ring(static_cast<std::size_t>(k_height) * padded_row);
        auto slot = [&](int padded_y) { return ring.data() + static_cast<std::size_t>(padded_y % k_height) * padded_row; };

        auto pad_row = [&](int padded_y)
        {
            const channel_type* in = row_channels(src, std::clamp(padded_y - radius_y, 0, height -1));
            float* out = slot(padded_y);
            for (std::size_t padded_x = 0; padded_x < x_source.size(); ++padded_x)
            {
                const channel_type* source = in + static_cast<std::ptrdiff_t>(x_source[padded_x]) * channel_count;
                for (int channel = 0; channel < channel_count; ++channel)
                {
                    out[padded_x * channel_count + channel] = static_cast<float>(source[channel]);
                }
            }
        };

        for (int padded_y = 0; padded_y < k_height - 1; ++padded_y)
        {
            pad_row(padded_y);
        }

        std::vector<pixel_type> pixels(static_cast<std::size_t>(width) * static_cast<std::size_t>(height));
        channel_type* destination = reinterpret_cast<channel_type*>(pixels.data());
        std::vector<float> acc(out_row); //acc; accumulator

        for (int y = 0; y < height; ++y)
        {
            pad_row(y + k_height -1);
        
            std::fill(acc.begin(), acc.end(), 0.0f);
            for (int k_y = 0; k_y < k_height; ++k_y)
            {
                const float* p_row = slot(y +k_y); //padded row
                const float* k_row = kernel.data() + static_cast<std::size_t>(k_y) * static_cast<std::size_t>(k_width);
                for (int k_x = 0; k_x < k_width; ++k_x)
                {
                    const float k_value = k_row[k_x];
                    const float* source = p_row + static_cast<std::size_t>(k_x) * channel_count;
                    for (std::size_t j = 0; j < out_row; ++j)
                    {
                        acc[j] += k_value * source[j];
                    }
                }
            }
            store_row(acc.data(), destination + static_cast<std::size_t>(y) * out_row, out_row);
        }
        return image<pixel_type>(width, height, std::move(pixels));
    
    }
}