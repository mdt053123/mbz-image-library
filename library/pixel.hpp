#pragma once
#include <cstdint>

using namespace std;

struct rgb_pixel {
    uint8_t r;
    uint8_t g;
    uint8_t b;
};


struct gray_pixel {
    uint8_t value;
};