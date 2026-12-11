include(FetchContent)

#google benchmark
FetchContent_Declare(
    googlebenchmark
    URL https://github.com/google/benchmark/archive/refs/tags/v1.9.1.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(BENCHMARK_ENABLE_TESTING        OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_GTEST_TESTS    OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_INSTALL        OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googlebenchmark)

#reference libraries (vcpkg on Windows, Homebrew on macOS)
find_package(OpenCV REQUIRED COMPONENTS core imgproc)

# Boost.GIL: 
find_package(boost_gil CONFIG QUIET)
if (NOT TARGET Boost::gil)
    find_package(Boost 1.80 CONFIG REQUIRED) 
    add_library(Boost::gil INTERFACE IMPORTED)
    target_link_libraries(Boost::gil INTERFACE Boost::headers)
endif()

add_executable(mbz_bench bench_resize.cpp   bench_convolve.cpp)
add_executable(lazy_vs_eager lazy_vs_eager.cpp)
target_link_libraries(lazy_vs_eager PRIVATE mbz::image)


target_link_libraries(mbz_bench PRIVATE
    mbz::image
    benchmark::benchmark_main
    ${OpenCV_LIBS}
    Boost::gil
)
target_compile_definitions(mbz_bench PRIVATE
    MBZ_BENCH_IMAGE="${PROJECT_SOURCE_DIR}/tests/test.jpg")   
if(MSVC)
    target_compile_options(mbz_bench PRIVATE /utf-8)
endif()

add_executable(mbz_classifier_bench classifier_benchmark.cpp)
target_link_libraries(mbz_classifier_bench PRIVATE mbz::image)
if(MSVC)
    target_compile_options(mbz_classifier_bench PRIVATE /utf-8)
endif()