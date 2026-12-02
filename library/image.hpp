#pragma once
#include <vector>
#include "pixel.hpp"

using namespace std;

template <typename PixelType>
class image {
public:
    /** Default constructor with no pixels and 0 width and height. */
    image() = default;

    /** Constructor that takes in width, height and pixels as parameters */
    image(int width, int height, std::vector<PixelType> pixel_data) {
        if (width < 0 || height < 0 || (width == 0) != (height == 0)) {
            throw std::invalid_argument("invalid image dimensions");
        }
        if (pixel_data.size() != static_cast<std::size_t>(width) * static_cast<std::size_t>(height)) {
            throw std::invalid_argument("pixel count does not match image dimensions");
        }
        width_ = width;
        height_ = height;
        pixels_ = std::move(pixel_data);
    }

    int get_width(){
        return width_;
    }
    int get_height(){
        return height_;
    }
private:
    vector<PixelType> pixels_;
    int width_{0};
    int height_{0};
    
};

