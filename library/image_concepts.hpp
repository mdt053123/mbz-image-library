#pragma once
#include <concepts>

namespace mbz {
    template <typename C>
    concept Channel = (std::unsigned_integral<C> &&
    !std::same_as<C, bool>) || std::floating_point<C>;

    template <typename P>
    concept Pixel = (P::channel_count > 0) && Channel<typename P::channel_type> && std::semiregular<P>;

    template <typename I>
    concept ReadableImage = requires (const I& img, int x, int y) {
        { img.width() } -> std::same_as<int>;
        { img.height() } -> std::same_as<int>;
        { img.at(x, y) } -> std::convertible_to<typename I::pixel_type>;
    } && Pixel<typename I::pixel_type>;

    template <typename I>
    concept WritableImage = ReadableImage<I> && requires (I& img, int x, int y) {
        { img.at(x, y) } -> std::assignable_from<typename I::pixel_type>;
    };
}