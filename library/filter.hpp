/**
@file filter.hpp
@brief helper functions shared by the filtering algorithms (e.g. resize, convolve.)
@details turns images into views, gives access to a row's raw channels, and converts float results back to the channel type.
 */

#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <limits>
#include <type_traits>
#include "image_concepts.hpp"
#include "image_view.hpp"

namespace mbz {
    /**
    @brief checks at compile time that a pixel holds only its channels, one after another, with no padding bytes.
    @details the filters treat a row of pixels as one long array of channels. E.g. a row of RGB pixels is read as R G B R G B ... 
    through a channel_type pointer (see row_channels). This works only if each pixel's memory holds just its channels and nothing else.
    @tparam P any type that satisfies Pixel.
    */
    template <Pixel P>
    inline constexpr bool is_flat_pixel = std::is_standard_layout_v<P> &&
    sizeof(P) == static_cast<std::size_t>(P::channel_count) * sizeof(typename P::channel_type);

    /**
    @brief makes a read-only view of an image without copying its pixels.
    @tparam ImageType any type that satisfies StridedImage. Its pixel type must satisfy is_flat_pixel (checked at compile time).
    @param img the source image. It must stay alive while the view is in use.
    @returns an image_view with the same width, height, stride and data pointer as img.
    */
    template <StridedImage ImageType>
    image_view<typename ImageType::pixel_type> to_view(const ImageType& img)
    {
        static_assert(is_flat_pixel<typename ImageType::pixel_type>, "pixel type cannot have padding");
        return image_view<typename ImageType::pixel_type>(img.width(), img.height(), img.stride(), img.data());

    }

    /**
    @brief pointer to the first channel of row y, for reading the row as a flat array of channels.
    @details the stride is counted in pixels, not bytes, so row y starts at v.data() + y * v.stride().
    For speed, the row index is only checked with assert, which is disabled when NDEBUG is defined (as in CMake release builds). 
    An out-of-range y is then not detected.
    @tparam P the pixel type of the view. It must satisfy is_flat_pixel.
    @param v the image view to read from.
    @param y row index, in [0, v.height() - 1].
    @returns pointer to v.width() * P::channel_count channels; valid as long as the viewed image exists.
    */
    template <Pixel P>
    const typename P::channel_type* row_channels(image_view<P> v, int y)
    {
        assert(y >= 0 && y < v.height());
        return reinterpret_cast<const typename P::channel_type*>(v.data() + static_cast<std::ptrdiff_t>(y) * v.stride());
    
    }


    /**
    @brief converts a float result to the channel type T.
    @details if T is floating point, the value is just cast. If T is an integer, the value is rounded to the nearest int and clamped to T's range.
    @tparam T the output channel type. It must be floating point or an integer of at most 16 bits (checked at compile time).
    @param v the value to convert.
    @returns v as a T, rounded and clamped if T is an integer.
     */

    template <typename T>
    T from_float(float v)
    {
        if constexpr (std::is_floating_point_v<T>)
        {
            return static_cast<T>(v);
        }
        else
        {
            static_assert(sizeof(T) <=2, "float math is for 8 or 16-bit channels.");
            constexpr float low = static_cast<float>(std::numeric_limits<T>::lowest());
            constexpr float high = static_cast<float>(std::numeric_limits<T>::max());
            return static_cast<T>(std::clamp(std::round(v), low, high));
        }
    }

    /**
    @brief converts a row of float values to the channel type T, using from_float on each value.
    @tparam T the output channel type.
    @ in pointer to n float values.
    @param out pointer to space for n values of type T.
    @param n number of values to convert (channels, not pixels). 
    */
    template <typename T>
    void store_row(const float* in, T* out, std::size_t n)
    {
        for (std::size_t j = 0; j < n; ++j)
        {
            out[j] = from_float<T>(in[j]);
        }
    }
}