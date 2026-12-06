#pragma once
#include "../library/image_concepts.hpp"
#include "../library/pixel.hpp"
#include "../library/image.hpp"
#include "../library/image_view.hpp"
#include <cstdint>

using namespace mbz;

static_assert(Channel<std::uint8_t>);
static_assert(Channel<float>);
static_assert(Pixel<rgb_pixel<std::uint8_t>>);
static_assert(Pixel<gray_pixel<std::uint8_t>>);
static_assert(Pixel<gray_pixel<float>>);
static_assert(ReadableImage<image_view<rgb_pixel<std::uint8_t>>>);
static_assert(ReadableImage<image_view<gray_pixel<std::uint8_t>>>);
static_assert(ReadableImage<image<rgb_pixel<std::uint8_t>>>);
static_assert(ReadableImage<image<gray_pixel<std::uint8_t>>>);
static_assert(WritableImage<image<rgb_pixel<std::uint8_t>>>);
static_assert(WritableImage<image<gray_pixel<std::uint8_t>>>);
static_assert(ReadableImage<const image<rgb_pixel<std::uint8_t>>>);
static_assert(ReadableImage<const image<gray_pixel<std::uint8_t>>>);
static_assert(StridedImage<const image<rgb_pixel<std::uint8_t>>>);
static_assert(StridedImage<image_view<rgb_pixel<std::uint8_t>>>);

static_assert(!WritableImage<image_view<rgb_pixel<std::uint8_t>>>);
static_assert(!WritableImage<image_view<gray_pixel<std::uint8_t>>>);
static_assert(!WritableImage<const image<rgb_pixel<std::uint8_t>>>);
static_assert(!WritableImage<const image<gray_pixel<std::uint8_t>>>);
static_assert(!Pixel<gray_pixel<int>>);
static_assert(!Pixel<gray_pixel<bool>>);
static_assert(!Pixel<int>);
static_assert(!Channel<int>);
static_assert(!Channel<bool>);
static_assert(!ReadableImage<int>);

template <Pixel PixelType>
struct DummyFalseImage {
    int width() const { return 0; }
    int height() const { return 0; }
    using pixel_type = PixelType;
};

static_assert(!ReadableImage<DummyFalseImage<rgb_pixel<std::uint8_t>>>);