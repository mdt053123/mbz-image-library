#pragma once
#include "io.hpp"
#include <format>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image.h"
#include "stb_image_write.h"

namespace mbz {
    std::vector<rgb_pixel<std::uint8_t>> rgb_encoder(stbi_uc* ptr, std::size_t pixel_count){
        std::vector<rgb_pixel<std::uint8_t>> pixels;
        for (std::size_t i = 0; i < pixel_count; ++i){
            rgb_pixel<std::uint8_t> temp{ptr[i*3], ptr[i*3+1], ptr[i*3+2]};
            pixels.push_back(temp);
        }
        return pixels;
    }

    std::vector<gray_pixel<std::uint8_t>> gray_encoder(stbi_uc* ptr, std::size_t pixel_count){
        std::vector<gray_pixel<std::uint8_t>> pixels;
        for (std::size_t i = 0; i < pixel_count; ++i){
            gray_pixel<std::uint8_t> temp{ptr[i]};
            pixels.push_back(temp);
        }
        return pixels;
    }


    image<rgb_pixel<std::uint8_t>> load_rgb_image(std::string_view filename){
        int image_width;
        int image_height;
        int channels;

        stbi_uc* load_pointer = stbi_load(std::string(filename).c_str(), &image_width, &image_height, &channels, 3);
        if(load_pointer==nullptr){
            std::string error_output = std::format("The image input library has determined the following error with your attempted image load: \n{}", stbi_failure_reason());
            throw std::invalid_argument(error_output);
        }
        std::size_t pixel_count = static_cast<std::size_t>(image_width) * static_cast<std::size_t>(image_height);
        std::vector<rgb_pixel<std::uint8_t>> pixels = rgb_encoder(load_pointer, pixel_count);
        stbi_image_free(load_pointer);

        return image(image_width, image_height, pixels);
    }

    image<gray_pixel<std::uint8_t>> load_gray_image(std::string_view filename){
        int image_width;
        int image_height;
        int channels;

        stbi_uc* load_pointer = stbi_load(std::string(filename).c_str(), &image_width, &image_height, &channels, 1);
        if(load_pointer==nullptr){
            std::string error_output = std::format("The image input library has determined the following error with your attempted image load: \n{}", stbi_failure_reason());
            throw std::invalid_argument(error_output);
        }
        std::size_t pixel_count = static_cast<std::size_t>(image_width) * static_cast<std::size_t>(image_height);
        std::vector<gray_pixel<std::uint8_t>> pixels = gray_encoder(load_pointer, pixel_count);
        stbi_image_free(load_pointer);

        return image(image_width, image_height, pixels);
        
    }



    void write_rgb_image(image_view<rgb_pixel<std::uint8_t>> img, std::string_view filename, supported_file_type file_type, int jpeg_quality){
        int result = 0;
        image<rgb_pixel<std::uint8_t>> packed;
        if (img.stride() != img.width()) {
            packed = image<rgb_pixel<std::uint8_t>>(img);
            img = packed.view();
        }

        switch(file_type) {
            case supported_file_type::png:
                result = stbi_write_png(std::string(filename).c_str(), img.width(), img.height(), 3, img.data() , img.stride() * 3);
                if(result==0){
                    throw std::runtime_error("Sorry, an error has occured while trying to output the image to a PNG file.");
                }

                if(filename.substr(filename.size()-std::min(static_cast<int>(filename.size()), 4)) != ".png") {
                    std::cerr << "Warning: you are not using .png as the extension name for your file. Please keep in mind that the outputted file is going to be encoded as a PNG, regardless of the extension.\n";
                }
                
                break;
            case supported_file_type::jpg:
                result = stbi_write_jpg(std::string(filename).c_str(),img.width(),img.height(),3,img.data(), jpeg_quality);
                if(result==0){
                    throw std::runtime_error("Sorry, an error has occured while trying to output the image to a JPG file.");
                }

                if(filename.substr(filename.size()-std::min(static_cast<int>(filename.size()), 4)) != ".jpg" and filename.substr(filename.size()-std::min(static_cast<int>(filename.size()), 5)) != ".jpeg") {
                    std::cerr << "Warning: you are not using .jpg or .jpeg as the extension name for your file. Please keep in mind that the outputted file is going to be encoded as a JPEG, regardless of the extension.\n";
                }

                break;

            case supported_file_type::bmp:
                result = stbi_write_bmp(std::string(filename).c_str(),img.width(),img.height(),3,img.data() );
                if(result==0){
                    throw std::runtime_error("Sorry, an error has occured while trying to output the image to a BMP file.");
                }

                if(filename.substr(filename.size()-std::min(static_cast<int>(filename.size()), 4)) != ".bmp") {
                    std::cerr << "Warning: you are not using .bmp as the extension name for your file. Please keep in mind that the outputted file is going to be encoded as a BMP, regardless of the extension.\n";
                }
                break;

            case supported_file_type::tga:
                result = stbi_write_tga(std::string(filename).c_str(),img.width(),img.height(),3,img.data() );
                if(result==0){
                    throw std::runtime_error("Sorry, an error has occured while trying to output the image to a TGA file.");
                }

                if(filename.substr(filename.size()-std::min(static_cast<int>(filename.size()), 4)) != ".tga") {
                    std::cerr << "Warning: you are not using .tga as the extension name for your file. Please keep in mind that the outputted file is going to be encoded as a TGA, regardless of the extension.\n";
                }

                break;
        }

    }

    void write_gray_image(image_view<gray_pixel<std::uint8_t>> img, std::string_view filename, supported_file_type file_type, int jpeg_quality){
        int result = 0;
        image<gray_pixel<std::uint8_t>> packed;
        if (img.stride() != img.width()) {
            packed = image<gray_pixel<std::uint8_t>>(img);
            img = packed.view();
        }
        switch(file_type) {
            case supported_file_type::png:
                result = stbi_write_png(std::string(filename).c_str(), img.width(), img.height(), 1,img.data() , img.stride());
                if(result==0){
                    throw std::runtime_error("Sorry, an error has occured while trying to output the image to a PNG file.");
                }

                if(filename.substr(filename.size()-std::min(static_cast<int>(filename.size()), 4)) != ".png") {
                    std::cerr << "Warning: you are not using .png as the extension name for your file. Please keep in mind that the outputted file is going to be encoded as a PNG, regardless of the extension.\n";
                }

                break;
            case supported_file_type::jpg:
                result = stbi_write_jpg(std::string(filename).c_str(),img.width(),img.height(),1,img.data() , jpeg_quality);
                if(result==0){
                    throw std::runtime_error("Sorry, an error has occured while trying to output the image to a JPG file.");
                }

                if(filename.substr(filename.size()-std::min(static_cast<int>(filename.size()), 4)) != ".jpg" and filename.substr(filename.size()-std::min(static_cast<int>(filename.size()), 5)) != ".jpeg") {
                    std::cerr << "Warning: you are not using .jpg or .jpeg as the extension name for your file. Please keep in mind that the outputted file is going to be encoded as a JPEG, regardless of the extension.\n";
                }

                break;

            case supported_file_type::bmp:
                result = stbi_write_bmp(std::string(filename).c_str(),img.width(),img.height(),1,img.data() );
                if(result==0){
                    throw std::runtime_error("Sorry, an error has occured while trying to output the image to a BMP file.");
                }

                if(filename.substr(filename.size()-std::min(static_cast<int>(filename.size()), 4)) != ".bmp") {
                    std::cerr << "Warning: you are not using .bmp as the extension name for your file. Please keep in mind that the outputted file is going to be encoded as a BMP, regardless of the extension.\n";
                }

                break;

            case supported_file_type::tga:
                result = stbi_write_tga(std::string(filename).c_str(),img.width(),img.height(),1,img.data() );
                if(result==0){
                    throw std::runtime_error("Sorry, an error has occured while trying to output the image to a TGA file.");
                }
                
                if(filename.substr(filename.size()-std::min(static_cast<int>(filename.size()), 4)) != ".tga") {
                    std::cerr << "Warning: you are not using .tga as the extension name for your file. Please keep in mind that the outputted file is going to be encoded as a TGA, regardless of the extension.\n";
                }

                break;
        }

    }
}