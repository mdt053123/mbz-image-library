#pragma once
#include "image.hpp"
#include "pixel.hpp"
#include "image_concepts.hpp"
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <concepts>
#include <vector>
#include <utility>



namespace mbz{

    /**
     * 
     * @brief the conversion standards and algorithms \c to_gray() currently supports.
     * 
     */
    enum class conversion_standards {
        luma_601, ///< algorithm from https://en.wikipedia.org/wiki/YCbCr#ITU-R_BT.601_conversion
        luma_709, ///< algorithm from https://en.wikipedia.org/wiki/YCbCr#ITU-R_BT.709_conversion
        average, ///< algorithm from https://www.dream3d.io/nx_reference_manual/html/SimplnxCore/ConvertColorToGrayScaleFilter.html
        lightness ///< algorithm from https://www.dream3d.io/nx_reference_manual/html/SimplnxCore/ConvertColorToGrayScaleFilter.html
    };

    /**
     * 
     * @brief method that takes in an image with RGB pixels and returns a new image with Grayscale pixels, with values converted from original RGB values.
     * 
     * @tparam ImageType a \c ReadableImage with pixel type \c rgb_pixel<std::uint8_t>
     * @param img the source image or view
     * @param standard chosen standard from \c conversion_standards
     * 
     * @returns image class instantiation with pixel type \c gray_pixel<std::uint8_t> 
     * 
     */
    template <ReadableImage ImageType>
    requires std::same_as<typename ImageType::pixel_type, rgb_pixel<std::uint8_t>>
    image<gray_pixel<std::uint8_t>> to_gray(const ImageType& img, conversion_standards standard) {
        int w = img.width();
        int h = img.height();
        std::vector<gray_pixel<uint8_t>> converted;
        converted.reserve(w*h);
        
        for (int y = 0; y < h; y++){
            for (int x =0; x<w; x++) {
                const rgb_pixel<std::uint8_t>& pix = img.at(x,y);
            
                int red = pix.r;
                int green = pix.g;
                int blue = pix.b;

                uint8_t gray_scaled_value = 0;

                switch(standard){
                    case conversion_standards::luma_601:
                        // algorithm from https://en.wikipedia.org/wiki/YCbCr#ITU-R_BT.601_conversion
                        gray_scaled_value = static_cast<std::uint8_t>(std::round((0.299 * red) + (0.587*green) + (0.114*blue)));
                        break;

                    case conversion_standards::luma_709:
                        // algorithm from https://en.wikipedia.org/wiki/YCbCr#ITU-R_BT.709_conversion
                        gray_scaled_value = static_cast<std::uint8_t>(std::round((0.2126 * red) + (0.7152*green) + (0.0722*blue)));
                        break;

                    case conversion_standards::average:
                        // algorithm from https://www.dream3d.io/nx_reference_manual/html/SimplnxCore/ConvertColorToGrayScaleFilter.html
                        gray_scaled_value = static_cast<std::uint8_t>(std::round((red + green + blue) /3.0));
                        break;

                    case conversion_standards::lightness:
                        gray_scaled_value = static_cast<std::uint8_t>((std::max(red, std::max(green, blue)) + std::min(red, std::min(green, blue)))/2);
                        break;
                    
                }

                gray_pixel<std::uint8_t> temp{gray_scaled_value};
                converted.push_back(temp);
                }
        }
        
        return image<gray_pixel<std::uint8_t>>(w,h,converted);

    }
}
