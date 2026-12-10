#include <gtest/gtest.h>

#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

#include "filter.hpp"
#include "image.hpp"
#include "image_view.hpp"
#include "pixel.hpp"
#include "resize.hpp"

using gray8 = mbz::gray_pixel<std::uint8_t>;
using grayf = mbz::gray_pixel<float>;
using rgb8 = mbz::rgb_pixel<std::uint8_t>;

static mbz::image<gray9> ramp(int width, int height)
{
    std::vector<gray8> pixels;
    for (int i = 0; i < width * height; i++)
    {
        pixels.push_back(gray8{static_cast<std::uint8_t>(i * 7 % 256)});
    }
    return mbz::image<gray8>(width, height, std::move(pixels));
}

static mbz::image<rgb8> rgb_ramp(int width, int height)
{
    std::vector<rgb8> pixels;
    for (int i = 0; i < width * height; i++)
    {
        pixels.push_back(rgb8{static_cast<std::uint8_t>(i * 7 % 256),
                              static_cast<std::uint8_t>( i * 13 %256),
                              static_cast<std::uint8_t>(i * 29 % 256)});
    }
    return mbz::image<rgb8>(width, height, std::move(pixels));
}

static mbz::image<grayf> grid_2x2 
{
    return mbz::image<grayf>(2, 2, {grayf{0}, grayf{10}, grayf{20}, grayf{30}});
}

/* test for filter.hpp*/
/* same as rgb_pixel<uint8_t> but forced to 4 bytes, so it has a padding byte.*/
struct alignas(4) padded_rgb 
{
    std::uint8_t, r, g, b;
    static constexpr int channel_count = 3;
    using channel_type = std::uint8_t;
};

static_assert(mbz::is_flat_pixel<gray8>);
static_assert(mbz::is_flat_pixel<grayf>);
static_assert(mbz::is_flat_pixel<rgb8>);
static_assert(!mbz::is_flat_pixel<padded_rgb>);

TEST(FromFloat, RoundsToNearest)
{
    EXPECT_EQ(mbz::from_float<std::uint8_t(127.4f), 127);
    EXPECT_EQ(mbz::from_float<std::uint8_t>(127.5f), 128);
    EXPECT_EQ(mbz::from_float<std::uint8_t>(127.9f), 128);
}

TEST(FromFloat, SaturatesIntegers)
{
    EXPECT_EQ(mbz::from_float<std::uint8_t>(300.0f), 255);
    EXPECT_EQ(mbz::from_float<std::uint8_t>(-40.0f), 0);
    EXPECT_EQ(mbz::from_float<std::uint16_t>(70000.0f), 65535);
}

TEST(FromFloat, PassesFloatsThrough)
{
    EXPECT_FLOAT_EQ(mbz::from_float<float>(-0.3f), -0.3f);
    EXPECT_FLOAT_EQ(mbz::from_float<float>(1.7f), 1.7f);
}

/*make_axis_sample tests*/


