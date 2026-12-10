/**
Expected to fail: bilinear_border is an enum class, so an int must not convert to it implicitly.
*/

#include "../../library/resize.hpp"
#include "../../library/pixel.hpp"
#include <cstdint>
#include <vector>

int main()
{
    using P = mbz::gray_pixel<std::uint8_t>;
    mbz::image<P> img(2, 2, std::vector<P>(4));

#ifdef MBZ_EXPECT_FAIL
    auto p = mbz::sample_bilinear(img, 0.5f, 0.5f, 0); ///< int instead of bilinear_border
#else
    auto p = mbz::sample_bilinear(img, 0.5f, 0.5f, mbz::bilinear_border::zero);
#endif
    (void)p;
}