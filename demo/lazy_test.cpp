#include "../library/pixel.hpp"
#include "../library/image.hpp"
#include "../library/lazy_views.hpp"
#include "../library/crop.hpp"
#include "../library/color_change.hpp"
#include "../library/io.hpp"

/* image src: https://www.pngfind.com/mpng/iJxbR_imagenes-random-png-cosas-random-png-transparent-png/*/
int main() {

    /* Lazy, Composable Views */
    mbz::conversion_standards standard = mbz::conversion_standards::luma_601;

    mbz::image<mbz::gray_pixel<std::uint8_t>> img1 { mbz::load_rgb_image("file.jpg") | mbz::crop(50, 50, 250, 250) | mbz::to_gray(standard) 
    | mbz::resize(25, 25) };

    mbz::write_gray_image(img1, "file_edited_lazy.jpg", mbz::supported_file_type::jpg);

    /* Normal, Eager Views */
    mbz::image<mbz::rgb_pixel<std::uint8_t>> img2_og { mbz::load_rgb_image("file.jpg") };
    mbz::image<mbz::rgb_pixel<std::uint8_t>> img2_cropped { mbz::crop(img2_og, 50, 50, 250, 250) };
    mbz::image<mbz::gray_pixel<std::uint8_t>> img2 { mbz::to_gray(img2_cropped, standard) };

    mbz::write_gray_image(img2, "file_edited_normal.jpg", mbz::supported_file_type::jpg);
}