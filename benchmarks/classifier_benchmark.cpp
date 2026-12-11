#include "classifier.hpp"
#include "artbench.hpp"
#include "pixel.hpp"
#include "resize.hpp"
#include "bench.hpp"
#include "io.hpp"
#include <chrono>
#include <format>
#include <iostream>
#include <string>

using namespace mbz;


std::vector<std::string> labels = {"impressionism", "impressionism", "impressionism", "realism", "realism", "realism", "romanticism", "romanticism", "romanticism", "expressionism", "expressionism", "expressionism", "baroque", "baroque", "baroque", "post_impressionism", "post_impressionism", "post_impressionism", "art_nouveau", "art_nouveau", "art_nouveau","surrealism", "surrealism", "surrealism", "ukiyo_e", "ukiyo_e", "ukiyo_e","renaissance", "renaissance", "renaissance"};

int main () {
    auto load_begin = std::chrono::steady_clock::now();
    dataset artbench = load_artbench_train("data/artbench-10-binary/artbench-10-batches-bin");
    auto load_end = std::chrono::steady_clock::now();

    std::cout << "The loading time for artbench is " << duration_cast<std::chrono::nanoseconds>(load_end - load_begin).count() << "ns\n";


    const std::vector<int> ks = {3, 5, 10, 100, 1000, 5000, 10000};
    std::vector<int> correct(ks.size(), 0);
    constexpr int runs = 5; 

    for (int i = 0; i < 30; i++) {
        std::string individual_filepath = std::format("data/bench_public_domains_images/bench_painting_{}.jpg", i);
        image<rgb_pixel<std::uint8_t>> painting = load_rgb_image(individual_filepath);

        std::cout << "Timings in run " << i << ":\n";
        for (std::size_t j = 0; j < ks.size(); j++) {
            const int k = ks[j];
            std::string prediction;

            ///< record the median time with measurement
            double ms = measurement([&] {
                prediction = classify(painting, artbench, k);
                return static_cast<long long>(prediction.size());
            }, runs);

            if (prediction == labels[i]) {
                correct[j]++;
            }

            std::cout << "k = " << k << ", " << ms << " ms (median of " << runs << ")\n";

            ///<write to csv
            write_to_csv("classify", std::format("painting_{}", i), k, ms);
        }
    }

    ///< print the sink
    std::cout << "sink: " << sink << "\n";

    std::cout << "Final accuracies: \n";
    for (std::size_t j = 0; j < ks.size(); j++) {
        std::cout << "k = " << ks[j] << ", " << correct[j] << " predictions (out of 30). Accuracy: "
                  << (correct[j] / 30.0) * 100 << "%\n";
    }
}



