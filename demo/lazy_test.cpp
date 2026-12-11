#include "../library/pixel.hpp"
#include "../library/image.hpp"
#include "../library/lazy_views.hpp"
#include "../library/crop.hpp"
#include "../library/color_change.hpp"
#include "../library/io.hpp"

/* image src: https://pdimagearchive.org/images/74a47e2a-d487-4050-8977-a190f1345fdd/ */
int main() {

    /* Lazy, Composable Views */
    mbz::conversion_standards standard = mbz::conversion_standards::luma_601;

    mbz::image<mbz::gray_pixel<std::uint8_t>> img1 { mbz::load_rgb_image("file.jpg") | mbz::crop(50, 50, 250, 250) | mbz::to_gray(standard) 
    | mbz::resize(128, 128) };

    mbz::write_gray_image(img1, "file_edited_lazy.jpg", mbz::supported_file_type::jpg);

    /* Normal, Eager Views */
    mbz::image<mbz::rgb_pixel<std::uint8_t>> img2_og { mbz::load_rgb_image("file.jpg") };
    auto img2_cropped = mbz::crop(img2_og, 50, 50, 250, 250);
    auto img2_grayed = mbz::to_gray(img2_cropped, standard);
    mbz::image<mbz::gray_pixel<std::uint8_t>> img2 = mbz::resize(img2_grayed, 128, 128);

    mbz::write_gray_image(img2, "file_edited_normal.jpg", mbz::supported_file_type::jpg);
}