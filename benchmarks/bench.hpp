#pragma once

#include <vector>
#include <chrono>
#include <algorithm>
#include <string>
#include <filesystem>
#include <iostream>
#include <fstream>

namespace mbz {
    inline long long sink = 0;

    template <typename Benchmark>
    double measurement(Benchmark b, int N = 10) {
        if (N < 1) {
            return 0;
        }

        sink += b();

        std::vector<double> times;
        times.reserve(N);

        for (int i = 0; i < N; i++) {
            auto start = std::chrono::steady_clock::now();
            auto result = b();
            auto end = std::chrono::steady_clock::now();
            auto duration = std::chrono::duration<double, std::milli>(end-start).count();
            times.push_back(duration);

            sink += result;
        }

        std::sort(times.begin(), times.end());

        return times[N/2];
    }

    inline void write_to_csv(const std::string& benchmark, const std::string& variant, int size, double median_ms) {
        bool exists = std::filesystem::exists("benchmarks.csv");
        std::ofstream file("benchmarks.csv", std::ios::app);

        if (!exists) {
            file << "benchmark,variant,size,median_ms\n";
        }

        file << benchmark << "," << variant << "," << size << "," << median_ms << "\n";
    }
}