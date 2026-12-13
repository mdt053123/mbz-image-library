# mbz image library

A C++20 image/image-manipulation library, supporting generic pixel types, safe through compile-time checks where possible, with composable views/lazy pipelines.
[Documentation](https://www.batuhanyeltekin.com/mbz/index.html)

## Requirements  
- C++20 Compiler
- CMake 3.21+
- For benchmarks (optional): OpenCV and Boost (for Boost.GIL)
- For documentation (optional): Doxygen, plus Graphviz for diagrams

## Building and Testing

From the root of the repository, configure and build as follows:

```bash
cmake --preset release
cmake --build --preset release
```

Run all tests (unit and compile-fail tests):

```bash
ctest --preset release
```

Note that there is also a `debug` preset available (e.g. `cmake --preset debug`)

### Optional: Documentation

With Doxygen installed:

```bash
cmake --build --preset release --target docs
```

Then open `build/release/docs/html/index.html`.

### Optional: Benchmarks

Benchmarks need OpenCV and Boost, and are off by default:

```bash
cmake --preset release -DMBZ_BUILD_BENCHMARKS=ON
cmake --build --preset release
```

The benchmark programs are in `build/release/benchmarks/`: `lazy_vs_eager`, `mbz_bench` (comparison with OpenCV and Boost.GIL), and `mbz_classifier_bench`, which needs the ArtBench-10 data in `data/` (and the 30 paintings, see below) and must be run from the project root.

## Tutorial

### Setup

```cpp
#include "image.hpp"         // mbz::image, mbz::image_view
#include "pixel.hpp"         // mbz::rgb_pixel, mbz::gray_pixel
#include "io.hpp"            // load_rgb_image, write_gray_image
#include "crop.hpp"          // eager crop
#include "color_change.hpp"  // eager to_gray, conversion_standards
#include "resize.hpp"        // eager resize
#include "convolve.hpp"      // kernel_2d, eager convolve
#include "lazy_views.hpp"    // lazy views and the | pipeline
```

In CMake, link the library so these headers are found:

```cmake
target_link_libraries(your_app PRIVATE mbz::image)
```

### Lazy Pipeline

```cpp
mbz::image<mbz::rgb_pixel<std::uint8_t>> img = mbz::load_rgb_image("file.jpg");

mbz::kernel_2d blur(3, 3, std::vector<float>(9, 1.0f / 9.0f)); // 3x3 box blur

mbz::image<mbz::gray_pixel<std::uint8_t>> out {
    img | mbz::crop(200, 220, 700, 700)
        | mbz::to_gray(mbz::conversion_standards::luma_601)
        | mbz::resize(256, 256)
        | mbz::convolve(blur)
};

mbz::write_gray_image(out, "out.png", mbz::supported_file_type::png);
```

### Eager Operations

```cpp
mbz::image<mbz::rgb_pixel<std::uint8_t>> img = mbz::load_rgb_image("file.jpg");
mbz::kernel_2d blur(3, 3, std::vector<float>(9, 1.0f / 9.0f)); // 3x3 box blur

auto cropped = mbz::crop(img, 200, 220, 700, 700); // view into img, no copying
auto gray = mbz::to_gray(cropped, mbz::conversion_standards::luma_601);
auto resized = mbz::resize(gray, 256, 256);
mbz::image<mbz::gray_pixel<std::uint8_t>> out = mbz::convolve(resized, blur);

mbz::write_gray_image(out, "out.png", mbz::supported_file_type::png);
```

These are both identical pixel-for-pixel.

## Lifetime Rule

`image_view` objects, views returned by crop, and lazy pipelines must not outlive their original image. This follows similar logic that is used for `std::string_view`, and is done so that we can prevent expensive copying. You can avoid this issue by materializing with `image<...>{ ... }`, and pipelines built from temporary images are safe as the data is moved properly. `image` owns pixels, `image_view` borrows them.

## Design Summary

### Concept Hierarchy

Hierarchy of Concepts to support generic types with constraints.
`Channel` -> `Pixel` -> `ReadableImage` -> `StridedImage` -> `WritableImage`.

`Channel` describes channel types of `Pixel` types, where `Pixel` describes generic pixel types. `ReadableImage` covers lazy views, `image_view`, and `image`, `StridedImage` covers `image_view`, `image`, and `WritableImage` covers just `image`. `WritableImage` adds mutable pixel access (`at(x, y)` can be assigned to), which only `image` provides. `StridedImage` requires a `stride()` member function as well as a `data()` member function for direct memory access, and `ReadableImage` must simply cover image-like objects (e.g. lazy views) that contain `width()`, `height()`, and `at(x, y)` member functions.

### Safety

Compile-fail tests, compile-time `static_assert` tests, and run-time bounds checks provide safety.

## Demo

A full example is provided in `demo/lazy_test.cpp`, along with `file.jpg`. Run it from `demo/`, since it reads `file.jpg` from the current folder.

## Data for Artwork Classifier

`mbz_classifier_bench` uses the ArtBench-10 dataset (32x32 CIFAR-binary version), which is not included in this repository. Download it from https://github.com/liaopeiyuan/artbench (direct link: https://artbench.eecs.berkeley.edu/files/artbench-10-binary.tar.gz), then extract it so the batch files end up in:

```
data/artbench-10-binary/artbench-10-batches-bin/
```

It also needs 30 paintings (3 per style), which are not included in this repository. Save them as `bench_painting_0.jpg` to `bench_painting_29.jpg` in:

```
data/bench_public_domains_images/
```

in this order of styles: impressionism (0–2), realism (3–5), romanticism (6–8), expressionism (9–11), baroque (12–14), post-impressionism (15–17), art nouveau (18–20), surrealism (21–23), ukiyo-e (24–26), renaissance (27–29). The benchmark checks its predictions against this order.

## Credits

By Michael Del Toro, Batuhan Yeltekin, Zin Nas

### References

**Algorithms and background**
- Bilinear interpolation (resize): StackOverflow answer, https://stackoverflow.com/a/27363838 (CC BY-SA 3.0). Parts of `resize.hpp` are adapted from it.
- Grayscale conversion, BT.601 and BT.709 weights: Wikipedia, "YCbCr", https://en.wikipedia.org/wiki/YCbCr
- Grayscale conversion, average and lightness methods: DREAM3D-NX manual, "Convert Color To GrayScale", https://www.dream3d.io/nx_reference_manual/html/SimplnxCore/ConvertColorToGrayScaleFilter.html
- Convolution: Lenovo glossary, "Convolution", https://www.lenovo.com/us/en/glossary/convolution/
- k-nearest-neighbor classification: Stanford CS231n notes, "Image Classification", https://cs231n.github.io/classification/
- Lazy views and pipelines:
  - KnowledgeGate, "C++20 Ranges and Views: Build Lazy Data Pipelines", https://www.knowledgegate.ai/blog/c20-ranges-and-views-build-lazy-data-pipelines
  - Boost.STLInterfaces tutorial, "View Adaptors", https://www.boost.org/doc/libs/develop/doc/html/boost_stlinterfaces/tutorial__view_adaptors.html
  - Thanks to TA Alex Xu for suggesting lazy, composable views, and for general feedback during the planning stage. Thanks also to Prof. Bjarne Stroustrup for help during planning stages, and for being a reliable source for advice!

**Third-party code**
- stb_image (v2.34) and stb_image_write by Sean Barrett, https://github.com/nothings/stb (public domain or MIT). Used for image loading and saving.

**Tools and libraries**
- GoogleTest v1.17.0 (unit tests)
- Google Benchmark v1.9.1 (benchmarks)
- OpenCV and Boost.GIL (benchmark comparisons)
- Doxygen and Graphviz (documentation)
- CMake (build)

**Data and Images**
- ArtBench-10: P. Liao, X. Li, X. Liu, K. Keutzer, "The ArtBench Dataset: Benchmarking Generative Models with Artworks", arXiv:2206.11404, 2022. https://github.com/liaopeiyuan/artbench. Images are under fair-use terms of their source sites (WikiArt, Ukiyo-e.org, The Surrealism Website); repository artifacts are MIT. Not included in this repository.
- Demo image (`demo/file.jpg`): Public Domain Image Archive, https://pdimagearchive.org/images/74a47e2a-d487-4050-8977-a190f1345fdd/
- Test image (`tests/test.jpg`): photo by **Zulfugar Karimov** on Unsplash, https://unsplash.com/photos/modern-city-skyline-with-distinctive-towers-reflecting-in-calm-water-YaLwoztpFLU (Unsplash License)
- Classifier benchmark paintings (`data/bench_public_domains_images/`): 30 public-domain paintings from Wikimedia Commons, collected by Batu. The full list with artists and links is in [benchmarks/PAINTINGS.md](benchmarks/PAINTINGS.md). They aren't included in this repository.

### AI Use

We used Claude (Anthropic) as an assistant. All library, test, and benchmark code in this repository was written by the team, and all design decisions were made by the team.

- **Michael:** explanations of C++ concepts and standard-library features (move semantics, forwarding references, concepts, initializer lists), explanations of compiler errors/error messages, suggestions for tools and build setup, and help planning the work split for the team. The Python plotting script and shell script used to generate the benchmark figures were written with assistance from Claude and are not included in this repository.
- **Batu:** explanations of C++ concepts and standard-library features, explanations of compiler errors/error messages, high-level overview of stb_image, finding public domain images, and suggestions for tools.
- **Zin:** explanations of basic C++ concepts and standard-library features, high-level overview of bilinear interpolation, convolution, explanations of compiler errors/error messages, suggestions for tools, build setup. AI-assisted generation of simple slide figures/images for ring, border lookup, inner loop. Used Microsoft Copilot search summary when developing convolution (convolve.hpp).