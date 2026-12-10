#include "../../library/resize.hpp"
#include "../../library/pixel.hpp"
#include <cstdint>

int main()
{
    mbz::image<mbz::gray_pixel<std::uint32_t>> img;

#ifdef MBZ_EXPECT_FAIL
    auto r = mbz::resize(img, 2, 2); ///< from_float static_assert must fire
    (void)r;
#endif
}