#pragma once
#include <opencv2/opencv.hpp>

cv::Mat getEdges(const cv::Mat& frame);
cv::Mat getMask(const cv::Mat& frame);
bool hasValidContours(const cv::Mat& edges);