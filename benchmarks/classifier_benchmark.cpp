#include "classifier.hpp"
#include "artbench.hpp"
#include "pixel.hpp"
#include "resize.hpp"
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


    int k3_prediction_count = 0;
    int k5_prediction_count = 0;
    int k10_prediction_count = 0;
    int k100_prediction_count = 0;
    int k1000_prediction_count = 0;
    int k5000_prediction_count = 0;
    int k10000_prediction_count = 0;

    for (int i = 0; i < 30; i++){
        std::string individual_filepath = std::format("data/bench_public_domains_images/bench_painting_{}.jpg",i);
        image<rgb_pixel<std::uint8_t>> painting = load_rgb_image(individual_filepath);
        auto k3_begin = std::chrono::steady_clock::now();
        std::string prediction_3 = classify(painting, artbench, 3);
        auto k3_end = std::chrono::steady_clock::now();
        auto k5_begin = std::chrono::steady_clock::now();
        std::string prediction_5 = classify(painting, artbench, 5);
        auto k5_end = std::chrono::steady_clock::now();
        auto k10_begin = std::chrono::steady_clock::now();
        std::string prediction_10 = classify(painting, artbench, 10);
        auto k10_end = std::chrono::steady_clock::now();
        auto k100_begin = std::chrono::steady_clock::now();
        std::string prediction_100 = classify(painting, artbench, 100);
        auto k100_end = std::chrono::steady_clock::now();
        auto k1000_begin = std::chrono::steady_clock::now();
        std::string prediction_1000 = classify(painting, artbench, 1000);
        auto k1000_end = std::chrono::steady_clock::now();
        auto k5000_begin = std::chrono::steady_clock::now();
        std::string prediction_5000 = classify(painting, artbench, 5000);
        auto k5000_end = std::chrono::steady_clock::now();
        auto k10000_begin = std::chrono::steady_clock::now();
        std::string prediction_10000 = classify(painting, artbench, 10000);
        auto k10000_end = std::chrono::steady_clock::now();


        if(prediction_3==labels[i]){
            k3_prediction_count++;
        }

        if(prediction_5==labels[i]){
            k5_prediction_count++;
        }

        if(prediction_10==labels[i]){
            k10_prediction_count++;
        }

        if(prediction_100==labels[i]){
            k100_prediction_count++;
        }

        if(prediction_1000==labels[i]){
            k1000_prediction_count++;
        }

        if(prediction_5000==labels[i]){
            k5000_prediction_count++;
        }

        if(prediction_10000==labels[i]){
            k10000_prediction_count++;
        }

        std::cout << "Timings in run " << i << ":\n";
        std::cout << "k = 3, " << duration_cast<std::chrono::nanoseconds>(k3_end - k3_begin).count() << "ns\n";
        std::cout << "k = 5, " << duration_cast<std::chrono::nanoseconds>(k5_end - k5_begin).count()<< "ns\n";
        std::cout << "k = 10, " << duration_cast<std::chrono::nanoseconds>(k10_end - k10_begin).count()<< "ns\n";
        std::cout << "k = 100, " << duration_cast<std::chrono::nanoseconds>(k100_end - k100_begin).count()<< "ns\n";
        std::cout << "k = 1000, " << duration_cast<std::chrono::nanoseconds>(k1000_end - k1000_begin).count()<< "ns\n";
        std::cout << "k = 5000, " << duration_cast<std::chrono::nanoseconds>(k5000_end - k5000_begin).count()<< "ns\n";
        std::cout << "k = 10000, " << duration_cast<std::chrono::nanoseconds>(k10000_end - k10000_begin).count()<< "ns\n";

        
    }

    std::cout << "Final accuracies: \n";
    std::cout << "k = 3, " << k3_prediction_count<< " predictions (out of 30). Accuracy: " << (k3_prediction_count/30.0)*100 << "%\n";
    std::cout << "k = 5, " << k5_prediction_count<< " predictions (out of 30). Accuracy: " << (k5_prediction_count/30.0)*100 << "%\n";
    std::cout << "k = 10, " << k10_prediction_count<< " predictions (out of 30). Accuracy: " << (k10_prediction_count/30.0)*100 << "%\n";
    std::cout << "k = 100, " << k100_prediction_count<< " predictions (out of 30). Accuracy: " << (k100_prediction_count/30.0)*100 << "%\n";
    std::cout << "k = 1000, " << k1000_prediction_count<< " predictions (out of 30). Accuracy: " << (k1000_prediction_count/30.0)*100 << "%\n";
    std::cout << "k = 5000, " << k5000_prediction_count<< " predictions (out of 30). Accuracy: " << (k5000_prediction_count/30.0)*100 << "%\n";
    std::cout << "k = 10000, " << k10000_prediction_count<< " predictions (out of 30). Accuracy: " << (k10000_prediction_count/30.0)*100 << "%\n";



}