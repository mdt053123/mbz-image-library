//Gtest for convolve.hpp

#include <gtest/gtest.h>

#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

#include "convolve.hpp"
#include "image.hpp"
#include "pixel.hpp"

using gray8 = mbz::gray_pixel<std::uint8_t>;
using grayf = mbz::gray_pixel<float>;
using rgb8 = mbz::rgb_pixel<std::uint8_t>;

/* 3x3 float image, 
value at (x, y) = y * 3 + x -> 0..8
*/

static mbz::image<grayf> grid_3x3()
{
    std::vector<grayf> pixels;
    for (int i =0; i < 9; ++i)
    {
        pixels.push_back(grayf{static_cast<float>(i)});
    }
    return mbz::image<grayf>(3, 3, std::move(pixels));
}

static mbz::image<rgb8> rgb_ramp(int width, int height)
{
    std::vector<rgb8> pixels;
    for (int i =0; i < width * height; ++i)
    {
        pixels.push_back(rgb8{static_cast<std::uint8_t>(i * 7 % 256),
                              static_cast<std::uint8_t>(i * 13 %256),
                              static_cast<std::uint8_t>(i * 29 % 256)});
    }
    return mbz::image<rgb8>(width, height, std::move(pixels));

}

static mbz::kernel_2d identity_3x3()
{
    return mbz::kernel_2d(3, 3, {0, 0, 0,
                                 0, 1, 0,
                                 0, 0, 0});
}

static mbz::kernel_2d box_3x3()
{
    return mbz::kernel_2d(3, 3, std::vector<float>(9, 1.0f / 9.0f));
}

TEST(Convolve, IdentityKernelPreservesGrayImage)
{
    const auto src = grid_3x3();
    const auto out = mbz::convolve(src, identity_3x3());

    ASSERT_EQ(out.width(), src.width());
    ASSERT_EQ(out.height(), src.height());
    for (int y = 0; y < src.height(); y++)
        for (int x =0; x < src.width(); x++)
            EXPECT_FLOAT_EQ(out.at(x, y).val, src.at(x, y).val) << "at (" << x << "," << y << ")";
}

TEST(Convolve, IdentityKernelPreservesRgbImage)
{
    const auto src = rgb_ramp(5, 4);
    const auto out = mbz::convolve(src, identity_3x3());

    ASSERT_EQ(out.width(), 5);
    ASSERT_EQ(out.height(), 4);
    for (int y = 0; y < 4; y++)
        for (int x = 0; x < 5; x++)
        {
            EXPECT_EQ(out.at(x, y).r, src.at(x, y).r);
            EXPECT_EQ(out.at(x, y).g, src.at(x, y).g);
            EXPECT_EQ(out.at(x, y).b, src.at(x, y).b);
        }
}


/*
Box blur with clamp border, more tests can be added later.

*/
/* Bottom-right (2, 2): the columns and rows read are {1, 2, 2}.
   Sum = 3*(1+2+2)*3 + (1+2+2)*3 = 60 -> 60 / 9
*/

TEST(Convolve, BoxBlurBottomRightCornerUsesClampedEdges)
{
    const auto out = mbz::convolve(grid_3x3(), box_3x3());
    EXPECT_NEAR(out.at(2, 2).val, 60.0f / 9.0f, 1e-5f);
}

/*
Bad kernels throw.
*/

TEST(Kernel2d, TooFewWeightsThrows)
{
    EXPECT_THROW((void)mbz::kernel_2d(3, 3, std::vector<float>(8, 1.0f)), std::invalid_argument);
}

TEST(Kernel2d, NegativeHeightThrows)
{
    EXPECT_THROW((void)mbz::kernel_2d(3, -1, std::vector<float>(3, 1.0f)), std::invalid_argument);
}

TEST(Kernel2d, AtOutOfBoundsThrows)
{
    const auto k = identity_3x3();
    EXPECT_THROW((void)k.at(3, 0), std::out_of_range);
    EXPECT_THROW((void)k.at(0, -1), std::out_of_range);
    EXPECT_FLOAT_EQ(k.at(1,1), 1.0f);
}