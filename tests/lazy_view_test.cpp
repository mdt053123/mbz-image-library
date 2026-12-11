#include <gtest/gtest.h>

#include <concepts>
#include <cstdint>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "color_change.hpp"
#include "crop.hpp"
#include "image.hpp"
#include "io.hpp"
#include "lazy_views.hpp"
#include "pixel.hpp"
#include "resize.hpp"

static const std::string input = (std::filesystem::path(__FILE__).parent_path() / "test.jpg").string();


TEST(LazyMatchesEager, Crop)
{
    mbz::image<mbz::rgb_pixel<std::uint8_t>> img1 { mbz::load_rgb_image(input) | mbz::crop(50, 50, 250, 250)};
    mbz::image<mbz::rgb_pixel<std::uint8_t>> img2 = mbz::load_rgb_image(input);
    mbz::image_view<mbz::rgb_pixel<std::uint8_t>> cropped = mbz::crop(img2,50,50,250,250);
    ASSERT_EQ(img1.width(), cropped.width());
    ASSERT_EQ(img1.height(), cropped.height());

    for (int y = 0; y < cropped.height(); y++) {
        for (int x = 0; x < cropped.width(); x++) {
            EXPECT_EQ(img1.at(x, y).r, cropped.at(x, y).r);
            EXPECT_EQ(img1.at(x, y).g, cropped.at(x, y).g);
            EXPECT_EQ(img1.at(x, y).b, cropped.at(x, y).b);
        }
    }

}

TEST(LazyMatchesEager, ToGray){
    mbz::image<mbz::gray_pixel<std::uint8_t>> lazy_gray_1 { mbz::load_rgb_image(input) | mbz::to_gray(mbz::conversion_standards::luma_601)};
    mbz::image<mbz::gray_pixel<std::uint8_t>> lazy_gray_2 { mbz::load_rgb_image(input) | mbz::to_gray(mbz::conversion_standards::luma_709)};
    mbz::image<mbz::gray_pixel<std::uint8_t>> lazy_gray_3 { mbz::load_rgb_image(input) | mbz::to_gray(mbz::conversion_standards::lightness)};
    mbz::image<mbz::gray_pixel<std::uint8_t>> lazy_gray_4 { mbz::load_rgb_image(input) | mbz::to_gray(mbz::conversion_standards::average)};

    mbz::image<mbz::rgb_pixel<std::uint8_t>> central = mbz::load_rgb_image(input);

    mbz::image<mbz::gray_pixel<std::uint8_t>> eager_gray_1 = mbz::to_gray(central, mbz::conversion_standards::luma_601);
    mbz::image<mbz::gray_pixel<std::uint8_t>> eager_gray_2 = mbz::to_gray(central, mbz::conversion_standards::luma_709);
    mbz::image<mbz::gray_pixel<std::uint8_t>> eager_gray_3 = mbz::to_gray(central, mbz::conversion_standards::lightness);
    mbz::image<mbz::gray_pixel<std::uint8_t>> eager_gray_4 = mbz::to_gray(central, mbz::conversion_standards::average);

    ASSERT_EQ(lazy_gray_1.width(), eager_gray_1.width());
    ASSERT_EQ(lazy_gray_1.height(), eager_gray_1.height());
    ASSERT_EQ(lazy_gray_2.width(), eager_gray_2.width());
    ASSERT_EQ(lazy_gray_2.height(), eager_gray_2.height());
    ASSERT_EQ(lazy_gray_3.width(), eager_gray_3.width());
    ASSERT_EQ(lazy_gray_3.height(), eager_gray_3.height());
    ASSERT_EQ(lazy_gray_4.width(), eager_gray_4.width());
    ASSERT_EQ(lazy_gray_4.height(), eager_gray_4.height());

    for (int y = 0; y < lazy_gray_1.height(); y++) {
        for (int x = 0; x < eager_gray_1.width(); x++) {
            EXPECT_EQ(lazy_gray_1.at(x, y).val, eager_gray_1.at(x, y).val);
        }
    }

    for (int y = 0; y < lazy_gray_2.height(); y++) {
        for (int x = 0; x < eager_gray_2.width(); x++) {
            EXPECT_EQ(lazy_gray_2.at(x, y).val, eager_gray_2.at(x, y).val);
        }
    }

    for (int y = 0; y < lazy_gray_3.height(); y++) {
        for (int x = 0; x < eager_gray_3.width(); x++) {
            EXPECT_EQ(lazy_gray_3.at(x, y).val, eager_gray_3.at(x, y).val);
        }
    }

    for (int y = 0; y < lazy_gray_4.height(); y++) {
        for (int x = 0; x < eager_gray_4.width(); x++) {
            EXPECT_EQ(lazy_gray_4.at(x, y).val, eager_gray_4.at(x, y).val);
        }
    }

}

TEST(LazyMatchesEager, Resize) {
    mbz::image<mbz::rgb_pixel<std::uint8_t>> img1 { mbz::load_rgb_image(input) | mbz::resize(100,100)};
    mbz::image<mbz::rgb_pixel<std::uint8_t>> img2 = mbz::load_rgb_image(input);
    mbz::image<mbz::rgb_pixel<std::uint8_t>> resized = mbz::resize(img2, 100, 100);

    ASSERT_EQ(img1.height(), 100);
    ASSERT_EQ(img1.width(), 100);
    ASSERT_EQ(resized.height(), 100);
    ASSERT_EQ(resized.width(), 100);

    for (int y = 0; y < img1.height(); y++) {
        for (int x = 0; x < resized.width(); x++) {
            EXPECT_EQ(img1.at(x, y).r, resized.at(x, y).r);
            EXPECT_EQ(img1.at(x, y).g, resized.at(x, y).g);
            EXPECT_EQ(img1.at(x, y).b, resized.at(x, y).b);
        }
    }

}

TEST(LazyMatchesEager, Convolve) {
    mbz::kernel_2d kernel(3, 3, {0, 0, 0, 0, 1, 0, 0, 0, 0});
    mbz::image<mbz::rgb_pixel<std::uint8_t>> img1 { mbz::load_rgb_image(input) | mbz::convolve(kernel)};
    mbz::image<mbz::rgb_pixel<std::uint8_t>> img2 = mbz::load_rgb_image(input);
    mbz::image<mbz::rgb_pixel<std::uint8_t>> convolved = mbz::convolve(img2, kernel);

    ASSERT_EQ(img1.height(), convolved.height());
    ASSERT_EQ(img1.width(), convolved.width());

    for (int y = 0; y < img1.height(); y++) {
        for (int x = 0; x < convolved.width(); x++) {
            EXPECT_EQ(img1.at(x, y).r, convolved.at(x, y).r);
            EXPECT_EQ(img1.at(x, y).g, convolved.at(x, y).g);
            EXPECT_EQ(img1.at(x, y).b, convolved.at(x, y).b);
        }
    }

}