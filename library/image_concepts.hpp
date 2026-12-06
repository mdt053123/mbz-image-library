#pragma once
#include <concepts>

namespace mbz {
    /**
     * @brief a concept for pixel channels
     * 
     * @details requires that a channel is an unsigned integral type (excluding bool) or floating point type
     * 
     * @tparam C the channel type
     */
    template <typename C>
    concept Channel = (std::unsigned_integral<C> &&
    !std::same_as<C, bool>) || std::floating_point<C>;

    /**
     * @brief a concept for pixels
     * 
     * @details requires that a pixel has a positive channel count, and has a valid channel type,
     * and is semiregular (copyable and default constructible)
     * 
     * @tparam P the pixel type
     */
    template <typename P>
    concept Pixel = (P::channel_count > 0) && Channel<typename P::channel_type> && std::semiregular<P>;

    /**
     * @brief a concept for readable images
     * 
     * @details requires that a readable image has accessors for width, height, and
     * pixel access at (x, y), as well as a valid pixel type. It does not require that
     * the readable image stores data or its address directly.
     * 
     * @tparam I the image type
     */
    template <typename I>
    concept ReadableImage = requires (const I& img, int x, int y) {
        { img.width() } -> std::same_as<int>;
        { img.height() } -> std::same_as<int>;
        { img.at(x, y) } -> std::convertible_to<typename I::pixel_type>;
    } && Pixel<typename I::pixel_type>;

    /**
     * @brief a concept for stridable images
     * 
     * @details requires that a stridable image follow all requirements of readable images,
     * and contain accessors for stride and pixel data. The stridable image is thus a readable image
     * stores data or the address of data (i.e. image, image_view).
     * 
     * @tparam I the image type
     */
    template <typename I>
    concept StridedImage = ReadableImage<I> && requires (const I& img) {
        { img.stride() } -> std::same_as<int>;
        { img.data() } -> std::convertible_to<const typename I::pixel_type*>;
    };

    /**
     * @brief a concept for writable images
     * 
     * @details requires that a writable image follow all requirements of stridable images,
     * and contain write access (i.e. the pixels must be mutable). Only regular images should
     * satisfy this, not views.
     * 
     * @tparam I the image type
     */
    template <typename I>
    concept WritableImage = StridedImage<I> && requires (I& img, int x, int y) {
        { img.at(x, y) } -> std::assignable_from<typename I::pixel_type>;
    };
}