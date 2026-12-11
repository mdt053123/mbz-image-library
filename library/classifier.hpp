#pragma once

#include "artbench.hpp"
#include "image.hpp"
#include "image_concepts.hpp"
#include "pixel.hpp"
#include "image_view.hpp"
#include "resize.hpp"
#include <fstream>
#include <cstdint>
#include <iostream>
#include <algorithm>
#include <array>
#include <utility>
#include <concepts>
#include <string>
#include <vector>
#include <stdexcept>

namespace mbz {


    //in designing the knn prediction algorithm here, we closely followed the concepts in https://cs231n.github.io/classification/ and appropriated to our needs. 

    /**
     * @brief calculates squared Euclidean distance between two images by subtracting every color value in a pixel in the test image by the corresponding color value in a pixel in the train image
     * @param train the \c dataset struct for the training images, as defined in \c artbench.hpp
     * @param train_index training image index
     * @param test the \c dataset struct for the testing images, as defined in \c artbench.hpp
     * @param test_index testing image index
     * @returns distance in integer form
     */

    

    inline int distance (dataset const& train, std::size_t train_index, dataset const& test, std::size_t test_index) {
        int total = 0;
        for (int i = 0; i < 3072; i++){
            std::uint8_t trainb = train.pixels[train_index * 3072 + i];
            std::uint8_t testb = test.pixels[test_index * 3072 + i];
            int trainbi = static_cast<int>(trainb);
            int testbi = static_cast<int>(testb);

            total += (testbi-trainbi) * (testbi-trainbi);

        }
        return total;
    }

    /**
     * 
     * @brief very simple prediction algorithm
     * @details computes distances between each train image and the test image (50k distances when using the entire ArtBench train set). it finds the \c knn closest neighbors, increments each label's vote for each determined neighbor, and returns the maximum one. in case of a tie, it iterates through all options and returns the label of the first label. 
     * @param train the \c dataset struct for the training images, as defined in \c artbench.hpp
     * @param query the \c dataset struct for the query image, as defined in \c artbench.hpp
     * @param knn the number of nearest neighbors that vote (must be between 1 and the training set size)
     * @returns predicted label
     */

    inline int predict(dataset const& train, dataset const& query, int knn){
        std::vector<std::pair<int, int>> dist_label_pairs;

        if(static_cast<std::size_t>(knn)<1 or static_cast<std::size_t>(knn)>train.labels.size()){
            throw std::invalid_argument("Inputted k is either too small (<1) or too large (exceeds training batch's size)");
        }

        for(std::size_t i = 0; i<train.labels.size(); i++){
            int calculated_dist = distance(train, i, query, 0);
            dist_label_pairs.push_back({calculated_dist, train.labels[i]});
        }


        std::nth_element(dist_label_pairs.begin(), dist_label_pairs.begin()+ knn, dist_label_pairs.end());
        std::sort(dist_label_pairs.begin(), dist_label_pairs.begin()+knn);

        std::array<int, 10> votes{};
        for (int j = 0; j < knn; j++){
            votes[dist_label_pairs[j].second]++;
        }

        int most_votes = *std::max_element(votes.begin(), votes.end());

        for (int j = 0; j < knn; j++){
            int label = dist_label_pairs[j].second;
            if (votes[label] == most_votes){
                return label;
            }
        }
        return dist_label_pairs[0].second;

    }

    /**
     * 
     * @brief non-complicated classifier that takes in image and spits out string label for prediction
     * @tparam ImageType a \c StridedImage with pixel type \c rgb_pixel<std::uint8_t>
     * @param img the source image or view
     * @param train the \c dataset struct for the training images, as defined in \c artbench.hpp
     * @param knn k
     * @return string with label
     */

    template <StridedImage ImageType>
    requires std::same_as<typename ImageType::pixel_type, rgb_pixel<std::uint8_t>>
    std::string classify(ImageType const& img, dataset const& train, int knn){
        image<rgb_pixel<std::uint8_t>> resized_img = resize(img, 32, 32);
        std::vector<std::uint8_t> compatible_pixels(3072);
        for (int y = 0; y < 32; y++){
            for (int x =0; x<32; x++) {
                const rgb_pixel<std::uint8_t>& pix = resized_img.at(x,y);
                compatible_pixels[x + (y*32)] = pix.r;
                compatible_pixels[1024 + x + (y*32)] = pix.g;
                compatible_pixels[2048 + x + (y*32)] = pix.b;
            }
        }

        dataset compatible_image;
        compatible_image.pixels = std::move(compatible_pixels);
        int prediction = predict(train, compatible_image, knn);

        if (prediction==0){
            return "impressionism";
        }

        else if (prediction==1){
            return "realism";
        }

        else if (prediction==2){
            return "romanticism";
        }

        else if (prediction==3){
            return "expressionism";
        }

        else if (prediction==4){
            return "baroque";
        }
        
        else if (prediction==5){
            return "post_impressionism";
        }

        else if (prediction==6){
            return "art_nouveau";
        }

        else if (prediction==7){
            return "surrealism";
        }

        else if (prediction==8){
            return "ukiyo_e";
        }

        else if (prediction==9){
            return "renaissance";
        }

        else {
            throw std::runtime_error("The prediction function returned a number that does not fall into any of the labels...");
        }

    }

}


