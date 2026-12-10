/*
*Some implementation of the functions are adapted from https://stackoverflow.com/a/27363838 (CC BY-SA 3.0). 
*Any direct implementation is noted when applicable.
*/ 
#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>
#include "filter.hpp"
#include "image.hpp"
#include "image_concepts.hpp"
#include "image_view.hpp"

namespace mbz {

    /** 
    @brief border policy for bilinear sampling outside the image.
    
    @details clamp is used by resize and it repeats the edge pixel.
    
    @details zero treats outside pixels as 0.
    
    */
    enum class bilinear_border
    {
        clamp,
        zero
    };


    /**
    @brief struct axis_sample is a bilinear sample for one axis with two neighbor indices and the fractional weight denoted by t.
    */
    struct axis_sample {
        int low; 
        int high;
        float t; ///<fraction between low and high (0 to 1), interpolation fraction.
    };


    /**
    @brief make_axis_sample limits coord to [-1, size] and the border changes what it returns.
    */
    inline axis_sample make_axis_sample(double coord, int size, bilinear_border border)
    {
        if (!(coord > -1.0)) coord = -1.0;
        if (coord > size) coord = size;

        const double base = std::floor(coord);
        int low = static_cast<int>(base);
        int high  = low + 1;
        const float t = static_cast<float>(coord - base);

        if (border == bilinear_border::clamp)
        {
            low = std::clamp(low, 0, size-1);
            high = std::clamp(high, 0, size -1);
        }

        else 
        {
            if (low < 0 || low >= size) low = -1;
            if (high < 0 || high >= size) high = -1;
        }

        return {low, high, t};
    }

    template <typename T, int C>
    float channel_or_zero(const T* row, int x, int c)
    {
        return (row != nullptr && x >= 0) ? static_cast<float>(row[static_cast<std::ptrdiff_t>(x) * C + c]) : 0.0f;
    }

    
    /** @brief blends the 4 neighbors for every channel.*/
    template <Pixel P>
    void blend_bilinear(image_view<P> src, axis_sample sx, axis_sample sy, typename P::channel_type* out)
    {
        using T = typename P::channel_type;
        constexpr int C = P::channel_count;

        const T* row0 = sy.low >= 0 ? row_channels(src, sy.low) : nullptr;
        const T* row1 = sy.high >= 0 ? row_channels(src, sy.high) : nullptr;
        const float a = sx.t;
        const float b = sy.t;

        for (int c =0; c < C; c++)
        {
            const float top_left = channel_or_zero<T, C>(row0, sx.low, c);
            const float top_right = channel_or_zero<T, C>(row0, sx.high, c);
            const float bottom_left = channel_or_zero<T, C>(row1, sx.low, c);
            const float bottom_right = channel_or_zero<T, C>(row1, sx.high, c);

            const float top = a * top_right + (-top_left * a + top_left);
            const float bottom = a * bottom_right + (-bottom_left * a + bottom_left);
            out[c] = from_float<T>(b * bottom + (-top * b + top));
            
        }
    }

    /**
    @brief sample of an image using bilinear interpolation at a real-valued position.

    @details pixel (i, j) sits at integer coordinates (i, j)
    
    @throws std::invalid_argument if img is empty.
    @returns the interpolated pixel at (x, y).
    
    */
    template <StridedImage ImageType>
    typename ImageType::pixel_type sample_bilinear(const ImageType& img, float x, float y,
                                                   bilinear_border border = bilinear_border::clamp)
    {
        using P = typename ImageType::pixel_type;

        if (img.width() == 0) 
        {
            throw std::invalid_argument("cannot have an empty image"); 
        }

        const image_view<P> src = to_view(img);
        P out {};
        blend_bilinear(src, make_axis_sample(x, src.width(), border),
                       make_axis_sample(y, src.height(), border),
                       reinterpret_cast<typename P::channel_type*>(&out));
    
        return out;
    }

    /**
    @brief remap_bilinear builds a new image based on the chosen point of the source image.

    @details defaults to a zero border.

    @throws std::invalid_argument when width or height is 0 or a negative int, xs/ys don't have width * height or the img is empty.
    @returns a new width x height image.
    */
    template <StridedImage ImageType>
    image<typename ImageType::pixel_type> remap_bilinear(const ImageType& img, int width, int height,
                                                        std::span<const float> xs, std::span<const float> ys,
                                                        bilinear_border border = bilinear_border::zero)
    {
        using P = typename ImageType::pixel_type;
        using T = typename P::channel_type;
        constexpr int C = P::channel_count;

        if (width <= 0 || height <= 0 || (width == 0) != (height ==0))
        {
            throw std::invalid_argument("width and height must be greater than zero");       
        }

        const std::size_t count = static_cast<std::size_t>(width) * static_cast<std::size_t>(height);
        if (xs.size() != count || ys.size() != count)
        {
            throw std::invalid_argument("coordinate count does not match output dimensions");
        }
        if (img.width() == 0)
        {
            throw std::invalid_argument("cannot sample an empty image");

        }

        const image_view<P> src = to_view(img);
        std::vector<P> pixels(count);
        T* dst = reinterpret_cast<T*>(pixels.data());

        for (int y =0; y < height; y++)
        {
            for (int x =0; x < width; x++)
            {
                const std::size_t i = static_cast<std::size_t>(y) * static_cast<std::size_t>(width) + static_cast<std::size_t>(x);
                blend_bilinear(src, make_axis_sample(xs[i], src.width(), border),
                                make_axis_sample(ys[i], src.height(), border), dst + i * C);
            }
        }
        return image<P>(width, height, std::move(pixels));
    }
    

    /**
    @brief bilinear resize that uses 4-neighbor blend. 

    @details pixel centres (i + 0.5) similar to OpenCV's INTER_LINEAR, making it a good comparison candidate. 
    Additionally, each column's and each row's sample is computed once. 

    @throws std::invalid_argument when width or height is 0/negative int, or img is empty.
    @returns a new width x height img.
    */
    template <StridedImage ImageType>
        image<typename ImageType::pixel_type> resize(const ImageType& img, int width, int height)
        {
            using P = typename ImageType::pixel_type;
            using T = typename P::channel_type;
            constexpr int C = P::channel_count;

            if (width <=0 || height <= 0)
            {
                throw std::invalid_argument("invalid image dimensions");
    
            }

            if (img.width() == 0)

            {
                throw std::invalid_argument("cannot resize an empty image");
            }

            const image_view<P> src = to_view(img);
            const double scale_x = static_cast<double>(src.width()) / width;
            const double scale_y = static_cast<double>(src.height()) / height;

            std::vector<axis_sample> cols(static_cast<std::size_t>(width));
            std::vector<axis_sample> rows(static_cast<std::size_t>(height));
            for (int x = 0; x < width; x++)
            {
                cols[x] = make_axis_sample((x + 0.5) * scale_x - 0.5, src.width(), bilinear_border::clamp);
            }
            for (int y = 0; y < height; y++)
            {
                rows[y] = make_axis_sample((y + 0.5) * scale_y - 0.5, src.height(), bilinear_border::clamp);
            
            }

            std::vector<P> pixels(static_cast<std::size_t>(width) * static_cast<std::size_t>(height));
            T* dst = reinterpret_cast<T*>(pixels.data());

            for (int y = 0; y < height; y++)
            {
                T* out_row = dst + static_cast<std::size_t>(y) * static_cast<std::size_t>(width) * C;
                for (int x =0; x < width; x++)
                {
                    blend_bilinear(src, cols[x], rows[y], out_row + static_cast<std::size_t>(x) * C);
                }
            }

            return image<P>(width, height, std::move(pixels));
        }
    
}
