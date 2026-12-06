#pragma once

namespace mbz {
    /**
     * @brief a pixel defined by (3) r, g, b values
     * 
     * @tparam T the channel type of the pixel
     */
    template <typename T>
    struct rgb_pixel {
        T r, g, b;
        static constexpr int channel_count = 3;
        using channel_type = T;
    };

    /**
     * @brief a pixel defined by (1) grayscale value
     * 
     * @tparam T the channel type of the pixel
     */
    template <typename T>
    struct gray_pixel {
        T val;
        static constexpr int channel_count = 1;
        using channel_type = T;
    };
}