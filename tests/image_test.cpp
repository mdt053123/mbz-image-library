/*
Testing for Images, Views, Algorithms...
*/

#include <gtest/gtest.h>

#include <cstdint>
#include <filesystem>
#include <stdexcept>
#include <vector>

#include "crop.hpp"
#include "image.hpp"
#include "image_view.hpp"
#include "io.hpp"
#include "pixel.hpp"

using gray = mbz::gray_pixel<std::uint8_t>;

/* 3X2 image with pixel values:
    0 1 2
    3 4 5
*/

static mbz::image<gray> make_test_image() 
{ std::vector<gray> pixels;
    for (std::uint8_t i = 0; i < 6; ++i)
    {
        pixels.push_back(gray{i});
    }
    return mbz::image<gray>(3, 2, pixels);

}

TEST(Image, DefaultIsEmpty)
{
    mbz::image<gray> img;
    EXPECT_EQ(img.width(), 0);
    EXPECT_EQ(img.height(), 0);
}

TEST(Image, RejectsWrongPixelCount)
{
    EXPECT_THROW(mbz::image<gray>(2, 2, std::vector<gray>(3)), std::invalid_argument);
}

TEST(Image, BadDimensions) {
    EXPECT_THROW(mbz::image<gray>(-5, 4, std::vector<gray>(3)), std::invalid_argument);
    EXPECT_THROW(mbz::image<gray>(0, 3, std::vector<gray>(3)), std::invalid_argument);
}

TEST(Image, CorrectAt) {
    mbz::image<gray> img = make_test_image();

    for (int x = 0; x < img.width(); x++) {
        for (int y = 0; y < img.height(); y++) {
            EXPECT_EQ(img.at(x, y).val, (*(img.data() + x + y*img.stride())).val);
        }
    }
}

TEST(Image, AtCanModifyPixel) {
    mbz::image<gray> img = make_test_image();

    img.at(0, 0) = gray{100};
    EXPECT_EQ(img.at(0, 0).val, gray{100}.val);
}

TEST(Image, AtOutOfBounds) {
    mbz::image<gray> img = make_test_image();

    EXPECT_THROW(img.at(100, 100), std::out_of_range);
    EXPECT_THROW(img.at(100, -5), std::out_of_range);
}

TEST(ImageView, MatchesBaseImage) {
    mbz::image<gray> img = make_test_image();
    mbz::image_view<gray> iv {img};

    EXPECT_EQ(iv.width(), img.width());
    EXPECT_EQ(iv.height(), img.height());
    for (int x = 0; x < iv.width(); x++) {
        for (int y = 0; y < iv.height(); y++) {
            EXPECT_EQ(iv.at(x, y).val, img.at(x, y).val);
        }
    }
}

TEST(ImageView, AtOutOfBounds) {
    mbz::image<gray> img = make_test_image();
    mbz::image_view<gray> iv {img};

    EXPECT_THROW(iv.at(100, 100), std::out_of_range);
    EXPECT_THROW(iv.at(-5, -5), std::out_of_range);
}

TEST(ImageView, ReconstructingImage) {
    mbz::image<gray> img = make_test_image();
    mbz::image_view<gray> iv {img};
    mbz::image<gray> new_img {iv};

    EXPECT_EQ(new_img.width(), img.width());
    EXPECT_EQ(new_img.height(), img.height());
    for (int x = 0; x < iv.width(); x++) {
        for (int y = 0; y < iv.height(); y++) {
            EXPECT_EQ(new_img.at(x, y).val, img.at(x, y).val);
        }
    }
}

TEST(Crop, CropWorks) {
    mbz::image<gray> img = make_test_image();
    mbz::image_view<gray> iv {img};

    mbz::image_view<gray> cropped = mbz::crop(iv, 1, 0, 2, 2);
    EXPECT_EQ(cropped.width(), 2);
    EXPECT_EQ(cropped.height(), 2);

    for (int x = 0; x < cropped.width(); x++) {
        for (int y = 0; y < cropped.height(); y++) {
            EXPECT_EQ(cropped.at(x, y).val, iv.at(x+1, y).val);
        }
    }
}

TEST(Crop, CropOfCrop) {
    mbz::image<gray> img = make_test_image();
    mbz::image_view<gray> iv {img};

    mbz::image_view<gray> cropped1 = mbz::crop(iv, 1, 0, 2, 2);
    mbz::image_view<gray> cropped2 = mbz::crop(cropped1, 0, 0, 1, 1);

    for (int x = 0; x < cropped2.width(); x++) {
        for (int y = 0; y < cropped2.height(); y++) {
            EXPECT_EQ(cropped2.at(x, y).val, iv.at(x+1, y).val);
        }
    }
}

TEST(Crop, BadCrop) {
    mbz::image<gray> img = make_test_image();
    mbz::image_view<gray> iv {img};

    EXPECT_THROW(mbz::crop(iv, -1, 0, 2, 2), std::out_of_range);
    EXPECT_THROW(mbz::crop(iv, 100, 100, 2, 2), std::out_of_range);
    EXPECT_THROW(mbz::crop(iv, 1, 0, 200, 2), std::out_of_range);
    EXPECT_THROW(mbz::crop(iv, 1, 0, 0, 2), std::invalid_argument);
    EXPECT_THROW(mbz::crop(iv, 1, 0, 2, 0), std::invalid_argument);
}

TEST(Crop, BuildImage) {
    mbz::image<gray> img = make_test_image();
    mbz::image_view<gray> iv {img};

    mbz::image_view<gray> cropped = mbz::crop(iv, 1, 0, 2, 2);
    mbz::image<gray> built_img {cropped};
    EXPECT_EQ(built_img.width(), cropped.width());
    EXPECT_EQ(built_img.height(), cropped.height());

    for (int x = 0; x < built_img.width(); x++) {
        for (int y = 0; y < built_img.height(); y++) {
            EXPECT_EQ(built_img.at(x, y).val, iv.at(x+1, y).val);
            EXPECT_EQ(built_img.at(x, y).val, cropped.at(x, y).val);
        }
    }
}