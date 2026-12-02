#include "io.hpp"
#include <format>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

image<rgb_pixel> load_rgb_image(std::string_view filename){
    int image_width;
    int image_height;
    int channels;

    stbi_uc* load_pointer = stbi_load(std::string(filename).c_str(), &image_width, &image_height, &channels, 3);
    if(load_pointer==nullptr){
        std::string error_output = std::format("The image input library has determined the following error with your attempted image load: \n{}", stbi_failure_reason());
        throw std::invalid_argument(error_output);
    }
    std::vector<rgb_pixel> pixels;
    std::size_t pixel_count = static_cast<std::size_t>(image_width) * static_cast<std::size_t>(image_height);
    for (std::size_t i = 0; i < pixel_count; ++i){
        rgb_pixel temp{load_pointer[i*3], load_pointer[i*3+1], load_pointer[i*3+2]};
        pixels.push_back(temp);
    }
    stbi_image_free(load_pointer);

    return image(image_width, image_height, pixels);
}

image<gray_pixel> load_gray_image(std::string_view filename){
    int image_width;
    int image_height;
    int channels;

    stbi_uc* load_pointer = stbi_load(std::string(filename).c_str(), &image_width, &image_height, &channels, 1);
    if(load_pointer==nullptr){
        std::string error_output = std::format("The image input library has determined the following error with your attempted image load: \n{}", stbi_failure_reason());
        throw std::invalid_argument(error_output);
    }
    std::vector<gray_pixel> pixels;
    std::size_t pixel_count = static_cast<std::size_t>(image_width) * static_cast<std::size_t>(image_height);
    for (std::size_t i = 0; i < pixel_count; ++i){
        gray_pixel temp{load_pointer[i]};
        pixels.push_back(temp);
    }
    stbi_image_free(load_pointer);

    return image(image_width, image_height, pixels);
    
}