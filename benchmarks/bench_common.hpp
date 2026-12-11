#pragma once

/**
@brief helpers shared by all benchmarks
*/

#include <cstdint>
#include <random>
#include <vector>
#include <opencv2/core.hpp>
#include <boost/gil.hpp>
#include "image.hpp"
#include "io.hpp"
#include "pixel.hpp"

namespace mbz_bench
{
using rgb8 = mbz::rgb_pixel<std::uint8_t>;

enum class input { random, photo };


/**
@brief the photo, loaded and decoded once
*/
inline const mbz::image<rgb8>& photo()
{
    static const mbz::image<rgb8> img = mbz::load_rgb_image(MBZ_BENCH_IMAGE);
    return img;
}



/** 
@brief same random image for every libray, built outside the timed loop.
*/
inline mbz::image<rgb8> make_random_image(int w, int h)
{
    std::mt19937 rng(12345);
    std::uniform_int_distribution<int> dist(0, 255);
    std::vector<rgb8> px(static_cast<std::size_t>(w) * static_cast<std::size_t>(h));
    for (auto& p : px)
    {
        p.r = static_cast<std::uint8_t>(dist(rng));
        p.g = static_cast<std::uint8_t>(dist(rng));
        p.b = static_cast<std::uint8_t>(dist(rng));
    }
    return mbz::image<rgb8>(w, h, std::move(px));
}

/**
@brief wraps the mbz RGB buffer as a OpenCV's namespace cv, cv::Mat.
*/
inline cv::Mat wrap_cv(const mbz::image<rgb8>& img)
{
    return cv::Mat(img.height(), img.width(), CV_8UC3,
                   const_cast<void*>(static_cast<const void*>(img.data())),
                   static_cast<std::size_t>(img.stride()) * sizeof(rgb8));
}

/**
@brief wraps the mbz RGB buffer as a read-only Boost.GIL view: no copy
*/
inline auto wrap_gil(const mbz::image<rgb8>& img)
{
    return boost::gil::interleaved_view(
        img.width(), img.height(),
        reinterpret_cast<const boost::gil::rgb8c_pixel_t*>(img.data()),
        static_cast<std::ptrdiff_t>(img.stride()) * static_cast<std::ptrdiff_t>(sizeof(rgb8)));
}

struct opencv_threads
{
    int previous;
    explicit opencv_threads(int n) : previous(cv::getNumThreads()) { cv::setNumThreads(n); }
    ~opencv_threads() { cv::setNumThreads(previous); }
    opencv_threads(const opencv_threads&) = delete;
    opencv_threads& operator=(const opencv_threads&) = delete;
};



}//namespace