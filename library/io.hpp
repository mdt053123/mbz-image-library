#pragma once
#include "pixel.hpp"
#include "image.hpp"
#include <string_view>
#include <cstdint>

namespace mbz {

    /**
     * 
     * @brief the file types the library can currently write to.
     * 
     */

    enum class supported_file_type {
        png,
        jpg,
        bmp,
        tga
    };

    /**
     * @brief method that loads an image file from a given filename and returns an \c image instantiation composed of RGB pixels.
     * 
     * @param filename the path of the file being loaded. Original file can be either in RGB or Grayscale format.
     * 
     * @returns instantiation of the \c image class template with pixel type \c rgb_pixel<std::uint8_t>
     * 
     */

    image<rgb_pixel<std::uint8_t>> load_rgb_image(std::string_view filename);

    /**
     * @brief method that loads an image file from a given filename and returns an \c image instantiation composed of Grayscale pixels.
     * 
     * @param filename the path of the file being loaded. Original file can be either in RGB or Grayscale format.
     * 
     * @returns instantiation of the \c image class template with pixel type \c gray_pixel<std::uint8_t>
     * 
     */

    image<gray_pixel<std::uint8_t>> load_gray_image(std::string_view filename);

    /**
     * @brief method that writes to an image file from an image_view with pixel type \c rgb_pixel<std::uint8_t> .
     * 
     * @param img \c image_view with pixel type \c rgb_pixel<std::uint8_t>
     * @param filename the path of the file being written to. The program overwrites the given the file, if it exists.
     * @param file_type supported filetype, from enum \c supported_file_type
     * @param jpeg_quality (optional) value that determines how much a JPEG file is compressed, with a lower number indicating more compression. Only needed for writing to JPEG files. Default is set to \c 0 , which \c stb_image_write.h interprets as \c 90 /
     * 
     */
    void write_rgb_image(image_view<rgb_pixel<std::uint8_t>> img, std::string_view filename, supported_file_type file_type, int jpeg_quality = 0);
   
     /**
     * @brief method that writes to an image file from an image_view with pixel type \c gray_pixel<std::uint8_t> .
     * 
     * @param img \c image_view with pixel type \c gray_pixel<std::uint8_t>
     * @param filename the path of the file being written to. The program overwrites the given the file, if it exists.
     * @param file_type supported filetype, from enum \c supported_file_type
     * @param jpeg_quality (optional) value that determines how much a JPEG file is compressed, with a lower number indicating more compression. Only needed for writing to JPEG files. Default is set to \c 0 , which \c stb_image_write.h interprets as \c 90 /
     * 
     * 
     */
   
    void write_gray_image(image_view<gray_pixel<std::uint8_t>> img, std::string_view filename, supported_file_type file_type, int jpeg_quality = 0);
}