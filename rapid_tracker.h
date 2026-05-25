#pragma once
#include <opencv2/opencv.hpp>
#include <opencv2/rapid.hpp>

class RapidTracker {
public:
    void init(const cv::Mat& vertices, const cv::Mat& faces);
    bool track(const cv::Mat& edges);

    cv::Mat rvec, tvec;

private:
    cv::Ptr<cv::rapid::Rapid> tracker;
    cv::Mat K;
};

