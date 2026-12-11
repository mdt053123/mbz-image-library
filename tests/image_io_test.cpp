/*Image I/O tests, using test.jpg.
The pixel at (1500, 40) is blue sky: (108, 187, 244).
*/

#include <gtest/gtest.h>

#include <cstdint>
#include <filesystem>
#include <string>

#include "color_change.hpp"
#include "crop.hpp"
#include "image.hpp"
#include "io.hpp"
#include "pixel.hpp"

using rgb = mbz::rgb_pixel<std::uint8_t>;
using gray = mbz::gray_pixel<std::uint8_t>;

static const auto png = mbz::supported_file_type::png;
static const auto jpg = mbz::supported_file_type::jpg;
static const auto bmp = mbz::supported_file_type::bmp;
static const auto tga = mbz::supported_file_type::tga;

static const std::string input = (std::filesystem::path(__FILE__).parent_path() / "test.jpg").string();

TEST(ImageIO, RgbFileIntoRgbImage)
{
    mbz::image<rgb> img = mbz::load_rgb_image(input);

    EXPECT_EQ(img.at(1500, 40).r, 108);
    EXPECT_EQ(img.at(1500, 40).g, 187);
    EXPECT_EQ(img.at(1500, 40).b, 244);

    mbz::write_rgb_image(img.view(), "rgb_rgb_out_rgb.png", png);
    mbz::write_gray_image(mbz::to_gray(img, mbz::conversion_standards::luma_601).view(), "rgb_rgb_out_gray.png", png);
}

TEST(ImageIO, RgbFileIntoGrayImage)
{
    mbz::image<gray> img = mbz::load_gray_image(input);

    EXPECT_EQ(img.at(1500, 40).val, 170);

    mbz::write_gray_image(img.view(), "rgb_gray_out_gray.png", png);
    mbz::write_rgb_image(mbz::load_rgb_image("rgb_gray_out_gray.png").view(), "rgb_gray_out_rgb.png", png);
}

TEST(ImageIO, GrayFileIntoRgbImage)
{
    mbz::write_gray_image(mbz::load_gray_image(input).view(), "gray_rgb_input.png", png);
    mbz::image<rgb> img = mbz::load_rgb_image("gray_rgb_input.png");

    EXPECT_EQ(img.at(1500, 40).r, 170);
    EXPECT_EQ(img.at(1500, 40).g, 170);
    EXPECT_EQ(img.at(1500, 40).b, 170);

    mbz::write_rgb_image(img.view(), "gray_rgb_out_rgb.png", png);
    mbz::write_gray_image(mbz::to_gray(img, mbz::conversion_standards::luma_601).view(), "gray_rgb_out_gray.png", png);
}

TEST(ImageIO, GrayFileIntoGrayImage)
{
    mbz::write_gray_image(mbz::load_gray_image(input).view(), "gray_gray_input.png", png);
    mbz::image<gray> img = mbz::load_gray_image("gray_gray_input.png");

    EXPECT_EQ(img.at(1500, 40).val, 170);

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

TEST(ImageIO, ConvertToJpg)
{
    mbz::write_rgb_image(mbz::load_rgb_image(input).view(), "converted.jpg", jpg);
    mbz::image<rgb> img = mbz::load_rgb_image("converted.jpg");

    EXPECT_NEAR(img.at(1500, 40).r, 108, 5);
    EXPECT_NEAR(img.at(1500, 40).g, 187, 5);
    EXPECT_NEAR(img.at(1500, 40).b, 244, 5);
}

TEST(ImageIO, ConvertToBmp)
{
    mbz::write_rgb_image(mbz::load_rgb_image(input).view(), "converted.bmp", bmp);
    mbz::image<rgb> img = mbz::load_rgb_image("converted.bmp");

    EXPECT_EQ(img.at(1500, 40).r, 108);
    EXPECT_EQ(img.at(1500, 40).g, 187);
    EXPECT_EQ(img.at(1500, 40).b, 244);
}

TEST(ImageIO, ConvertToTga)
{
    mbz::write_rgb_image(mbz::load_rgb_image(input).view(), "converted.tga", tga);
    mbz::image<rgb> img = mbz::load_rgb_image("converted.tga");

    EXPECT_EQ(img.at(1500, 40).r, 108);
    EXPECT_EQ(img.at(1500, 40).g, 187);
    EXPECT_EQ(img.at(1500, 40).b, 244);
}


TEST(ImageIO, CroppedViewRoundTrip)
{
    mbz::image<rgb> color = mbz::load_rgb_image(input);
    mbz::image_view<rgb> color_crop = mbz::crop(color, 1200, 400, 100, 50);
    ASSERT_NE(color_crop.stride(), color_crop.width());

    mbz::write_rgb_image(color_crop, "cropped_rgb.bmp", bmp);
    mbz::image<rgb> color_back = mbz::load_rgb_image("cropped_rgb.bmp");
    ASSERT_EQ(color_back.width(), 100);
    ASSERT_EQ(color_back.height(), 50);

    mbz::image<gray> mono = mbz::load_gray_image(input);
    mbz::image_view<gray> mono_crop = mbz::crop(mono, 1200, 400, 100, 50);
    ASSERT_NE(mono_crop.stride(), mono_crop.width());

    mbz::write_gray_image(mono_crop, "cropped_gray.bmp", bmp);
    mbz::image<gray> mono_back = mbz::load_gray_image("cropped_gray.bmp");
    ASSERT_EQ(mono_back.width(), 100);
    ASSERT_EQ(mono_back.height(), 50);

    for(int i = 0; i < 100; i++){
        for(int j = 0; j< 50; j++){
            ASSERT_EQ(color_crop.at(i, j).r,color_back.at(i,j).r);
            ASSERT_EQ(color_crop.at(i, j).g,color_back.at(i,j).g);
            ASSERT_EQ(color_crop.at(i, j).b,color_back.at(i,j).b);
        }
    }


    for(int i = 0; i < 100; i++){
        for(int j = 0; j< 50; j++){
            ASSERT_EQ(mono_crop.at(i, j).val,mono_back.at(i,j).val);
        }
    }
}
