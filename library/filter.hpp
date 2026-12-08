/* filter.hpp holds helpers. */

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
    template <Pixel P>
    inline constexpr bool is_flat_pixel = std::is_standard_layout_v<P> &&
    sizeof(P) == static_cast<std::size_t>(P::channel_count) * sizeof(typename P::channel_type);

    template <StridedImage ImageType>
    image_view<typename ImageType::pixel_type> to_view(const ImageType& img)
    {
        static_assert(is_flat_pixel<typename ImageType::pixel_type>, "pixel type cannot have padding");
        return image_view<typename ImageType::pixel_type>(img.width(), img.height(), img.stride(), img.data());

    }

    /*Pointer to the row y. Fo speed bounds are asserted.*/

    template <Pixel P>
    const typename P::channel_type* row_channels(image_view<P> v, int y)
    {
        assert(y >= 0 && y < v.height());
        return reinterpret_cast<const typename P::channel_type*>(v.data() + static_cast<std::ptrdiff_t>(y) * v.stride());
    
    }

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

    /* Convert one row into the output channel type.*/
    template <typename T>
    void store_row(const float* in, T* out, std::size_t n)
    {
        for (std::size_t j = 0; j < n; ++j)
        {
            out[j] = from_float<T>(in[j]);
        }
    }
}