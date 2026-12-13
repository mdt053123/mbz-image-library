/**
@brief convolve benchmark comparing mbz, Boost.GIL and OpenCV.
@details mbz and filter2D do full 2D work (k*k per pixel); sepFilter2D and GIL do two 1D passes.
*/

#include <benchmark/benchmark.h>
#include <cmath>
#include <string>
#include <vector>
#include <opencv2/imgproc.hpp>
#include <boost/gil/image_processing/kernel.hpp>
#include <boost/gil/image_processing/convolve.hpp>
#include "bench_common.hpp"
#include "convolve.hpp"

namespace
{
using namespace mbz_bench;
namespace gil = boost::gil;

enum class library { mbz, opencv_2d, opencv_2d_1thread, opencv_sep_1thread, gil_sep };

///< kernels
std::vector<float> gaussian_1d(int k)
{
    /*
    default sigma formula from OpenCV getGaussianKernel (sigma <= 0 case)
    source: https://docs.opencv.org/4.13.0/d4/d86/group__imgproc__filter.html 
    */
    const double sigma = 0.3 * ((k-1) * 0.5 - 1) + 0.8;
    std::vector<float> w(static_cast<std::size_t>(k));
    double sum = 0.0;
    for (int i = 0; i < k; i++)
    {
        const double x = i - (k - 1) / 2.0;
        w[i] = static_cast<float>(std::exp(-x * x / (2 * sigma * sigma)));
        sum += w[i];
    }
    for (auto& v :w) v = static_cast<float>(v / sum);
    return w;
}


///< kxk kernel

std::vector<float> outer(const std::vector<float>& k1)
{
    const std::size_t k = k1.size();
    std::vector<float> w(k * k);
    for (std::size_t y = 0; y < k; y++)
        for (std::size_t x = 0; x < k; x++)
            w[y * k + x] = k1[y] * k1[x];
    return w;
}

///< one timed loop per library

void time_mbz(benchmark::State& state, const mbz::image<rgb8>& src, const std::vector<float>& k1)
{
    const int k = static_cast<int>(k1.size());
    const mbz::kernel_2d kernel(k, k, outer(k1));

    for (auto _ : state)
    {
        auto out = mbz::convolve(src, kernel);
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
}

void time_opencv_2d(benchmark::State& state, const mbz::image<rgb8>& src,
                    const std::vector<float>& k1, int threads)
{
    const int k = static_cast<int>(k1.size());
    std::vector<float> k2 = outer(k1);
    const cv::Mat kernel(k, k, CV_32F, k2.data());
    const cv::Mat cv_src = wrap_cv(src);
    const opencv_threads guard(threads);

    for (auto _ : state)
    {
        cv::Mat out;
        cv::filter2D(cv_src, out, -1, kernel, cv::Point(-1, -1), 0, cv::BORDER_REPLICATE);
        benchmark::DoNotOptimize(out.data);
        benchmark::ClobberMemory();
    }
}

void time_opencv_sep(benchmark::State& state, const mbz::image<rgb8>& src,
                     std::vector<float> k1, int threads)
{
    const int k = static_cast<int>(k1.size());
    const cv::Mat kernel(k, 1, CV_32F, k1.data());
    const cv::Mat cv_src = wrap_cv(src);
    const opencv_threads guard(threads);

    for (auto _ : state)
    {
        cv::Mat out;
        cv::sepFilter2D(cv_src, out, -1, kernel, kernel, cv::Point(-1, -1), 0, cv::BORDER_REPLICATE);
        benchmark::DoNotOptimize(out.data);
        benchmark::ClobberMemory();
    }
}


void time_gil_sep(benchmark::State& state, const mbz::image<rgb8>& src, const std::vector<float>& k1)
{
    const auto gil_src = wrap_gil(src);
    const gil::kernel_1d<float> kernel(k1.begin(), k1.size(), k1.size() / 2);

    for (auto _ : state)
    {
        gil::rgb8_image_t tmp(src.width(), src.height()); ///<row-pass result
        gil::rgb8_image_t out(src.width(), src.height()); ///< fresh allocation
        gil::correlate_rows<gil::rgb32f_pixel_t>(gil_src, kernel, gil::view(tmp),
                                                 gil::boundary_option::extend_constant);
        gil::correlate_cols<gil::rgb32f_pixel_t>(gil::const_view(tmp), kernel, gil::view(out),
                                                 gil::boundary_option::extend_constant);
        benchmark::DoNotOptimize(gil::interleaved_view_get_raw_data(gil::view(out)));
        benchmark::ClobberMemory();
    }
}

///< the benchmark

/**
@brief range(0): kernel size k (kxk).
range(1): square size of the random image. 
*/


void BM_Convolve(benchmark::State& state, library lib, input in)
{
    mbz::image<rgb8> random_src;
    if (in == input::random)
    {
        const int n = static_cast<int>(state.range(1));
        random_src = make_random_image(n, n);
    }

    const mbz::image<rgb8>& src = (in == input::random) ? random_src : photo();

    const int k = static_cast<int>(state.range(0));
    const std::vector<float> k1 = gaussian_1d(k);

    switch (lib)
    {
        case library::mbz:                  time_mbz(state, src, k1);               break;
        case library::opencv_2d:            time_opencv_2d(state, src, k1, -1);     break;
        case library::opencv_2d_1thread:    time_opencv_2d(state, src, k1, 1);      break;
        case library::opencv_sep_1thread:  time_opencv_sep(state, src, k1, 1);     break;
        case library::gil_sep:              time_gil_sep(state, src, k1);           break;     
    }

    state.SetItemsProcessed(state.iterations() *
                            static_cast<std::int64_t>(src.width()) * src.height());
    state.SetLabel(std::to_string(src.width()) + "x" + std::to_string(src.height()) +
                  ", " + std::to_string(k) + "x" + std::to_string(k) + " kernel");
}

} ///< namespace

///< randomimages: {3, 5, 7, 9} kernels at 1024.
#define MBZ_CONV_RANDOM_ARGS \
    ArgsProduct({{3, 5, 7, 9}, {1024}}) ->ArgNames({"k", "size"})->Unit(benchmark::kMillisecond)

BENCHMARK_CAPTURE(BM_Convolve, mbz_random,                  library::mbz,                   input::random)->MBZ_CONV_RANDOM_ARGS;
BENCHMARK_CAPTURE(BM_Convolve, opencv_2d_random,            library::opencv_2d,             input::random)->MBZ_CONV_RANDOM_ARGS;
BENCHMARK_CAPTURE(BM_Convolve, opencv_2d_1thread_random,    library::opencv_2d_1thread,     input::random)->MBZ_CONV_RANDOM_ARGS;
BENCHMARK_CAPTURE(BM_Convolve, opencv_sep_1thread_random,   library::opencv_sep_1thread,    input::random)->MBZ_CONV_RANDOM_ARGS;
BENCHMARK_CAPTURE(BM_Convolve, gil_sep_random,              library::gil_sep,                input::random)->MBZ_CONV_RANDOM_ARGS;

///< photo at its original size: same kernels
#define MBZ_CONVO_PHOTO_ARGS \
    Arg(3)->Arg(5)->Arg(7)->Arg(9)->ArgNames({"k"})->Unit(benchmark::kMillisecond)

BENCHMARK_CAPTURE(BM_Convolve, mbz_photo,                   library::mbz,                       input::photo)->MBZ_CONVO_PHOTO_ARGS;
BENCHMARK_CAPTURE(BM_Convolve, opencv_2d_photo,             library::opencv_2d,                 input::photo)->MBZ_CONVO_PHOTO_ARGS;
BENCHMARK_CAPTURE(BM_Convolve, opencv_2d_1thread_photo,     library::opencv_2d_1thread,         input::photo)->MBZ_CONVO_PHOTO_ARGS;
BENCHMARK_CAPTURE(BM_Convolve, opencv_sep_1thread_photo,    library::opencv_sep_1thread,        input::photo)->MBZ_CONVO_PHOTO_ARGS;
BENCHMARK_CAPTURE(BM_Convolve, gil_sep_photo,               library::gil_sep,                    input::photo)->MBZ_CONVO_PHOTO_ARGS;