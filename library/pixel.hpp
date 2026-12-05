#pragma once

namespace mbz {
    template <typename T>
    struct rgb_pixel {
        T r, g, b;
        static constexpr int channel_count = 3;
        using channel_type = T;
    };

    template <typename T>
    struct gray_pixel {
        T val;
        static constexpr int channel_count = 1;
        using channel_type = T;
    };
}