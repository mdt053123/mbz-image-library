/*Startert tests.
Instantiate crop(), image(image_view) and at()
*/

#include <gtest/gtest.h>

#include <cstdint>
#include <filesystem>
#include <stdexcept>
#include <vector>

#include "crop.hpp"
#include "image.hpp"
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

