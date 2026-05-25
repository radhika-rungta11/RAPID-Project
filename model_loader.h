#pragma once
#include <opencv2/opencv.hpp>

bool loadOBJ(
    const std::string& path,
    cv::Mat& vertices,
    cv::Mat& faces
);