#pragma once

#include <fstream>
#include <cstdint>
#include <iostream>
#include <vector>
#include <format>
#include <string>
#include <filesystem>
#include <stdexcept>

namespace mbz {
    /**
     * 
     * @brief struct for organizing a dataset (primarily used for ArtBench). Since artbench files come in binary folders, this is an easy structure to intake that data.
     */

    struct dataset {
        std::vector<std::uint8_t> labels;
        std::vector<std::uint8_t> pixels;
    };

    /**
     * @brief loads artbench training data
     * @returns the artbench dataset with struct \c dataset
     */

    inline dataset load_artbench_train (std::string folderpath) {
        dataset artbench;

        for(int i=1; i<=5; i++){
            std::string filepath = std::format("{}/data_batch_{}.bin", folderpath, i);

            std::ifstream file(filepath, std::ios::binary);
            if (!file) {
                std::string erroneous = std::format("Sorry, there was an error trying to open ArtBench data batch {}.", i);
                throw std::runtime_error(erroneous);
            }

            auto batchsize = std::filesystem::file_size(filepath);
            if (batchsize%3073!=0){
                std::string erroneous = std::format("Soooo this batch upload can wait... (oasis reference). Batch {} does not seem to have the correct size.", i);
                throw std::runtime_error(erroneous);
            }

            std::uint8_t label;

            for (std::size_t j=0; j<(batchsize/3073);j++){
                if (!file.read(reinterpret_cast<char*>(&label), 1)) {
                    std::string erroneous = std::format("Could not read label from batch {}", i);
                    throw std::runtime_error(erroneous);

                }

                std::size_t old_size = artbench.pixels.size();
                artbench.pixels.resize(old_size + 3072);

                if (!file.read(reinterpret_cast<char*>(artbench.pixels.data() + old_size), 3072)) {
                    std::string erroneous = std::format("File ended in the middle of batch {}", i);
                    throw std::runtime_error(erroneous);

                }

                artbench.labels.push_back(label);

            }

        }

        return artbench;
    }

    /**
     * @brief loads artbench test data
     * @returns the artbench test dataset with struct \c dataset
     */

    inline dataset load_artbench_test (std::string folderpath) {
        dataset artbench;
        std::string filepath = folderpath + "/test_batch.bin";


        std::ifstream file(filepath, std::ios::binary);
        if (!file) {
            throw std::runtime_error("Sorry, there was an error reading in the test batch.");
        }

        auto batchsize = std::filesystem::file_size("data/artbench-10-binary/artbench-10-batches-bin/test_batch.bin");
        if (batchsize%3073!=0){
            throw std::runtime_error("Soooo the test batch upload can wait... (oasis reference). Test batch does not seem to have the correct size.");
        }

        std::uint8_t label;

        for (std::size_t j=0; j<(batchsize/3073);j++){
            if (!file.read(reinterpret_cast<char*>(&label), 1)) {
                throw std::runtime_error("Could not read label from test batch");

            }

            std::size_t old_size = artbench.pixels.size();
            artbench.pixels.resize(old_size + 3072);

            if (!file.read(reinterpret_cast<char*>(artbench.pixels.data() + old_size), 3072)) {
                throw std::runtime_error("File ended in the middle of test batch");

            }

            artbench.labels.push_back(label);

        }


        return artbench;
    }
}

