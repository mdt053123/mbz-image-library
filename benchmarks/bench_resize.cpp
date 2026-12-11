/**
@brief resize benchmark comparing mbz, Boost.GIL and OpenCV 
*/

#include <benchmark/benchmark.h>
#include <cstdint>
#include <random>
#include <vector>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <boost/gil.hpp>
#include <boost/gil/extension/numeric/sampler.hpp>
#include <boost/gil/extension/numeric/resample.hpp>
#include "image.hpp"
#include "io.hpp"
#include "pixel.hpp"
#include "resize.hpp"
#include <string>


namespace
{
using rgb8 = mbz::rgb_pixel<std::uint8_t>;


enum class library {mbz, opencv_default, opencv_1thread, gil };
enum class input { random, photo};

///< inputs

/**
@brief the photo, loaded and decoded once, never inside the timed loop.
*/
const mbz::image<rgb8>& photo()
{
    static const mbz::image<rgb8> img = mbz::load_rgb_image(MBZ_BENCH_IMAGE);
    return img;
}


/**
@brief same random image for every library, built outside the timed loop.
*/
mbz::image<rgb8> make_random_image(int w, int h)
{
    std::mt19937 rng(12345); ///< the random number generator (Mersenne Twister) whose period is 2^19937, seeded with 12345 so the sequence is deterministic.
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
one timed loop per library
*/

void time_mbz(benchmark::State& state, const mbz::image<rgb8>& src, int w, int h)
{
    for (auto _ : state)
    {
        auto out = mbz::resize(src, w, h); ///< allocates its result
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
}

void time_opencv(benchmark::State& state, const mbz::image<rgb8>& src, int w, int h, int threads)
{
    ///< Wraps the mbz buffer, no copy, cv::Mat ignores channel order, so the bytes are identical.
    const cv::Mat cv_src(src.height(), src.width(), CV_8UC3,
                         const_cast<void*>(static_cast<const void*>(src.data())),
                         static_cast<std::size_t>(src.stride()) * sizeof(rgb8));
    
    const int prev_threads = cv::getNumThreads();
    cv::setNumThreads(threads); ///< -1 = OpenCV default

    for (auto _ : state)
    {
        cv::Mat out;
        cv::resize(cv_src, out, cv::Size(w, h), 0, 0, cv::INTER_LINEAR);
        benchmark::DoNotOptimize(out.data);
        benchmark::ClobberMemory();
    }

    cv::setNumThreads(prev_threads);
}

void time_gil(benchmark::State& state, const mbz::image<rgb8>& src, int w, int h)
{
    namespace gil = boost::gil;
    const auto gil_src = gil::interleaved_view(
        src.width(), src.height(),
        reinterpret_cast<const gil::rgb8c_pixel_t*>(src.data()),
        static_cast<std::ptrdiff_t>(src.stride()) * static_cast<std::ptrdiff_t>(sizeof(rgb8)));

    for (auto _ : state)
    {
        gil::rgb8_image_t out(w, h); ///< new allocation, similar to mbz
        gil::resize_view(gil_src, gil::view(out), gil::bilinear_sampler{});
        benchmark::DoNotOptimize(gil::interleaved_view_get_raw_data(gil::view(out)));
        benchmark::ClobberMemory();
    }
}

/* the benchmark */

void BM_Resize(benchmark::State& state, library lib, input in)
{
    mbz::image<rgb8> random_src;
    if (in == input::random)
    {
        const int n = static_cast<int>(state.range(1));
        random_src = make_random_image(n, n);
    }
    const mbz::image<rgb8>& src = (in == input::random) ? random_src : photo();

    const bool up = state.range(0) == 1;
    const int w = up ? src.width() * 2 : src.width() / 2;
    const int h = up ? src.height() * 2 : src.height() / 2;

    switch (lib)
    {
        case library::mbz: time_mbz(state, src, w, h); break;
        case library::opencv_default: time_opencv(state, src, w, h, -1); break;
        case library::opencv_1thread: time_opencv(state, src, w, h, 1); break;
        case library::gil:            time_gil(state, src, w, h);       break;
    }

    state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(w) * h);
    state.SetLabel(std::to_string(src.width()) + "x" + std::to_string(src.height()) +
                   " -> " + std::to_string(w) + "x" + std::to_string(h));
}



} ///< namespace


///< photo at its original size: {down, up}
#define MBZ_PHOTO_ARGS \
    Arg(0)->Arg(1)->ArgNames({"up"})->Unit(benchmark::kMillisecond)


BENCHMARK_CAPTURE(BM_Resize, mbz_photo,             library::mbz,            input::photo)->MBZ_PHOTO_ARGS;
BENCHMARK_CAPTURE(BM_Resize, opencv_photo,          library::opencv_default, input::photo)->MBZ_PHOTO_ARGS;
BENCHMARK_CAPTURE(BM_Resize, opencv_1thread_photo,  library::opencv_1thread, input::photo)->MBZ_PHOTO_ARGS;
BENCHMARK_CAPTURE(BM_Resize, gil_photo,             library::gil,            input::photo)->MBZ_PHOTO_ARGS;


///< random images: {down, up} x {512, 1024, 2048, 4096}

#define MBZ_RANDOM_ARGS \
    ArgsProduct({{0,1}, {512, 1024, 2048, 4096}})->ArgNames({"up", "size"})->Unit(benchmark::kMillisecond)

BENCHMARK_CAPTURE(BM_Resize, mbz_random,            library::mbz,               input::random)->MBZ_RANDOM_ARGS;
BENCHMARK_CAPTURE(BM_Resize, opencv_random,         library::opencv_default,    input::random)->MBZ_RANDOM_ARGS;
BENCHMARK_CAPTURE(BM_Resize, opencv_1thread_random, library::opencv_1thread,    input::random)->MBZ_RANDOM_ARGS;
BENCHMARK_CAPTURE(BM_Resize, gil_random,            library::gil,               input::random)->MBZ_RANDOM_ARGS;