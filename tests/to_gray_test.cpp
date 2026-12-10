/*to_gray() tests, using file.png.
The pixel at (150, 100) is on the red part of the mushroom: (231, 75, 60).
*/

#include <gtest/gtest.h>

#include <cstdint>
#include <filesystem>
#include <string>

#include "color_change.hpp"
#include "image.hpp"
#include "io.hpp"
#include "pixel.hpp"

using gray = mbz::gray_pixel<std::uint8_t>;

static const auto png = mbz::supported_file_type::png;

static const std::string input = (std::filesystem::path(__FILE__).parent_path() / "file.png").string();

TEST(ToGray, Luma601)
{
    mbz::image<gray> img = mbz::to_gray(mbz::load_rgb_image(input), mbz::conversion_standards::luma_601);
    mbz::write_gray_image(img.view(), "to_gray_luma_601.png", png);
    EXPECT_EQ(img.at(150, 100).val, 120);
}

TEST(ToGray, Luma709)
{
    mbz::image<gray> img = mbz::to_gray(mbz::load_rgb_image(input), mbz::conversion_standards::luma_709);
    mbz::write_gray_image(img.view(), "to_gray_luma_709.png", png);
    EXPECT_EQ(img.at(150, 100).val, 107);
}

TEST(ToGray, Average)
{
    mbz::image<gray> img = mbz::to_gray(mbz::load_rgb_image(input), mbz::conversion_standards::average);
    mbz::write_gray_image(img.view(), "to_gray_average.png", png);
    EXPECT_EQ(img.at(150, 100).val, 122);
}

TEST(ToGray, Lightness)
{
    mbz::image<gray> img = mbz::to_gray(mbz::load_rgb_image(input), mbz::conversion_standards::lightness);
    mbz::write_gray_image(img.view(), "to_gray_lightness.png", png);
    EXPECT_EQ(img.at(150, 100).val, 145);
}
