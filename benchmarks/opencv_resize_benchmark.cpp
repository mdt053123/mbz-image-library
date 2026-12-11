#include "bench.hpp"
#include "pixel.hpp"
#include "io.cpp"
#include "resize.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>

using namespace mbz;

int main(){

    for(int i = 0; i < 30; i++){
        std::string individual_filepath = std::format("data/bench_public_domains_images/bench_painting_{}.jpg",i);
        cv::Mat cvimg = cv::imread(individual_filepath);

        cv::Mat fin;
        double cv_resize = measurement([&]{cv::resize(cvimg, fin, cv::Size(50,50),0,0,cv::INTER_LINEAR); return fin.data[0];});

        image<rgb_pixel<std::uint8_t>> painting = load_rgb_image(individual_filepath);

        double mbz_resize = measurement([&]{image<rgb_pixel<std::uint8_t>> resized = resize(painting,50,50); return resized.height();});

        write_to_csv("resize",std::format("opencv-image{}",i),2500,cv_resize);
        write_to_csv("resize",std::format("mbz-image{}",i),2500,mbz_resize);
    }

}