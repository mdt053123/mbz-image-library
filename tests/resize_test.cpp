#include <gtest/gtest.h>

#include <cstdint>
#include <stdexcept>
#include <vector>
#include "image.hpp"
#include "pixel.hpp"
#include "resize.hpp"

using gray = mbz::gray_pixel<std::uint8_t>;

TEST(Resize, OutputHasRequestedDimensions)
{
    mbz::image<gray> img(2, 2, std::vector<gray>(4, gray{10}));
    auto out = mbz::resize(img, 5, 3);
    EXPECT_EQ(out.width(), 5);
    EXPECT_EQ(out.height(), 3);
}

TEST(Resize, SameSizeIsIdentity)
{
    mbz::image<gray> img(3, 2, {gray{0}, gray{1}, gray{2}, gray{3}, gray{4}, gray{5}});
    auto out = mbz::resize(img, 3, 2);
    for (int y = 0; y < img.height(); y++)
        for (int x = 0; x < img.width(); x++)
            EXPECT_EQ(out.at(x, y).val, img.at(x, y).val);
}

TEST(Resize, ConstantImageStaysConstant)
{
    mbz::image<gray> img(3, 3, std::vector<gray>(9, gray{77}));
    auto out = mbz::resize(img, 7, 5);
    for (int y = 0; y < out.height(); y++)
        for (int x = 0; x < out.width(); x++)
            EXPECT_EQ(out.at(x,y).val, 77);
}

TEST(Resize, UpscaleInterpolates)
{
    // 2x1 {0, 100} -> 4x1. Pixel centre sampling gives coords -0.25, 0.25, 0.75, 1.25
    mbz::image<gray> img(2, 1, {gray{0}, gray{100}});
    auto out = mbz::resize(img, 4, 1);
    EXPECT_EQ(out.at(0, 0).val, 0);
    EXPECT_EQ(out.at(1, 0).val, 25);
    EXPECT_EQ(out.at(2, 0).val, 75);
    EXPECT_EQ(out.at(3, 0).val, 100);
}

TEST(Resize, InvalidArgumentsThrow)
{
    mbz::image<gray> img(2, 2, std::vector<gray>(4));
    EXPECT_THROW(mbz::resize(img, 0, 2), std::invalid_argument);
    EXPECT_THROW(mbz::resize(img, 2, -1), std::invalid_argument);
    EXPECT_THROW(mbz::resize(mbz::image<gray>{}, 2, 2), std::invalid_argument);
}
