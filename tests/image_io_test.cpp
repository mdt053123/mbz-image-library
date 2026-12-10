/*Image I/O tests, using file.png.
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

using rgb = mbz::rgb_pixel<std::uint8_t>;
using gray = mbz::gray_pixel<std::uint8_t>;

static const auto png = mbz::supported_file_type::png;
static const auto jpg = mbz::supported_file_type::jpg;

static const std::string input = (std::filesystem::path(__FILE__).parent_path() / "file.png").string();

TEST(ImageIO, RgbFileIntoRgbImage)
{
    mbz::image<rgb> img = mbz::load_rgb_image(input);

    EXPECT_EQ(img.at(150, 100).r, 231);
    EXPECT_EQ(img.at(150, 100).g, 75);
    EXPECT_EQ(img.at(150, 100).b, 60);

    mbz::write_rgb_image(img.view(), "rgb_rgb_out_rgb.png", png);
    mbz::write_gray_image(mbz::to_gray(img, mbz::conversion_standards::luma_601).view(), "rgb_rgb_out_gray.png", png);
}

TEST(ImageIO, RgbFileIntoGrayImage)
{
    mbz::image<gray> img = mbz::load_gray_image(input);

    EXPECT_EQ(img.at(150, 100).val, 120);

    mbz::write_gray_image(img.view(), "rgb_gray_out_gray.png", png);
    mbz::write_rgb_image(mbz::load_rgb_image("rgb_gray_out_gray.png").view(), "rgb_gray_out_rgb.png", png);
}

TEST(ImageIO, GrayFileIntoRgbImage)
{
    mbz::write_gray_image(mbz::load_gray_image(input).view(), "gray_rgb_input.png", png);
    mbz::image<rgb> img = mbz::load_rgb_image("gray_rgb_input.png");

    EXPECT_EQ(img.at(150, 100).r, 120);
    EXPECT_EQ(img.at(150, 100).g, 120);
    EXPECT_EQ(img.at(150, 100).b, 120);

    mbz::write_rgb_image(img.view(), "gray_rgb_out_rgb.png", png);
    mbz::write_gray_image(mbz::to_gray(img, mbz::conversion_standards::luma_601).view(), "gray_rgb_out_gray.png", png);
}

TEST(ImageIO, GrayFileIntoGrayImage)
{
    mbz::write_gray_image(mbz::load_gray_image(input).view(), "gray_gray_input.png", png);
    mbz::image<gray> img = mbz::load_gray_image("gray_gray_input.png");

    EXPECT_EQ(img.at(150, 100).val, 120);

    mbz::write_gray_image(img.view(), "gray_gray_out_gray.png", png);
    mbz::write_rgb_image(mbz::load_rgb_image("gray_gray_out_gray.png").view(), "gray_gray_out_rgb.png", png);
}

TEST(ImageIO, MismatchedExtensionWarns)
{
    mbz::image<rgb> img = mbz::load_rgb_image(input);

    testing::internal::CaptureStderr();
    mbz::write_rgb_image(img.view(), "so_sally_can_wait.png", jpg);
    EXPECT_NE(testing::internal::GetCapturedStderr(), "");
}
