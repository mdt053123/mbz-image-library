#include <random>
#include <cstdint>
#include <vector>
#include <iostream>
#include "bench.hpp"
#include "../library/image.hpp"
#include "../library/image_view.hpp"
#include "../library/lazy_views.hpp"
#include "../library/pixel.hpp"
#include "../library/image_concepts.hpp"
#include "../library/convolve.hpp"
#include "../library/color_change.hpp"
#include "../library/resize.hpp"
#include "../library/crop.hpp"
#include "../library/convolve.hpp"

namespace mbz {
    image<rgb_pixel<std::uint8_t>> make_image(int size) {
        std::vector<rgb_pixel<std::uint8_t>> pixels;
        pixels.reserve(size*size);

        using my_engine = std::default_random_engine;
	    using my_distribution = std::uniform_int_distribution<>;

	    my_engine eng {};
	    my_distribution dist {0, 255};
	    auto generate = [&](){ return dist(eng); };

        for (int i = 0; i < size * size; i++) {
            rgb_pixel<std::uint8_t> pix { static_cast<std::uint8_t>(generate()), static_cast<std::uint8_t>(generate()), static_cast<std::uint8_t>(generate()) };
            pixels.push_back(pix);
        }

        return image<rgb_pixel<std::uint8_t>> {size, size, std::move(pixels)};
    }

    kernel_2d box_kernel(int k) {
        std::vector<float> weights;
        weights.reserve(k*k);

        for (int i = 0; i < k * k; i++) {
            weights.push_back(1.f / (k*k));
        }

        return kernel_2d { k, k, std::move(weights) };
    }

    template <ReadableImage ImageType>
    long long pixel_sum(const ImageType& img) {
        long long total = 0;

        for (int y = 0; y < img.height(); y++) {
            for (int x = 0; x < img.width(); x++) {
                total += static_cast<long long>(img.at(x, y).r);
            }
        }

        return total;
    }

    void bench_pipeline() {
        for (int size : { 512, 2048, 4096 }) {
            image<rgb_pixel<std::uint8_t>> img = make_image(size);

            int x = size / 4;
            int y = size / 4;

            int w = size / 2;
            int h = size / 2;

            conversion_standards standard = conversion_standards::luma_601;

            double ms_eager = measurement([&]{
                auto out = resize(to_gray(crop(img, x, y, w, h), standard), 256, 256);
                return out.width();
             }, 10);

             write_to_csv("lazy_pipeline", "eager", size, ms_eager);

             double ms_lazy = measurement([&]{
                image<gray_pixel<std::uint8_t>> out { img | crop(x, y, w, h) | to_gray(standard) | resize(256, 256) };
                return out.width();
             }, 10);

             write_to_csv("lazy_pipeline", "lazy", size, ms_lazy);
        }
    }

    void bench_reread() {
        kernel_2d k = box_kernel(3);

        for (int size : { 512, 1024, 2048 }) {
            auto img = make_image(size);

            double ms_eager = measurement([&]{
                auto out = convolve(img, k);
                return pixel_sum(out) + pixel_sum(out);
            }, 10);

            write_to_csv("lazy_convolve_reread", "eager", size, ms_eager);

            double ms_lazy = measurement([&]{
                auto view = img | convolve(k);
                return pixel_sum(view) + pixel_sum(view);
            }, 5);

            write_to_csv("lazy_convolve_reread", "lazy", size, ms_lazy);
            
            double ms_materialized = measurement([&]{
                image<rgb_pixel<std::uint8_t>> out { img | convolve(k) };
                return pixel_sum(out) + pixel_sum(out);
            }, 10);

            write_to_csv("lazy_convolve_reread", "materialized", size, ms_materialized);
        }
    }
}

int main() {
    mbz::bench_pipeline();
    mbz::bench_reread();
    std::cout << "sink: " << mbz::sink << "\n";
}