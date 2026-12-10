#include "../../library/convolve.hpp"
#include <cstdint>

struct alignas(4) padded_pixel ///< sizeof 4, but only 1 channel byte
{
    static constexpr int channel_count = 1;
    using channel_type = std::uint8_t;
    std::uint8_t v{};
};

int main()
{
    mbz::image<padded_pixel> img;
    mbz::kernel_2d k(1, 1, {1.0f});
#ifdef MBZ_EXPECT_FAIL
    auto r = mbz::convolve(img, k); ///< to_view static_assert must fire
    (void)r;
#endif
}