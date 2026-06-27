#include <opencv2/opencv.hpp>
#include "model_loader.h"
#include "rapid_tracker.h"
#include "utils.h" 

int main() {

    cv::Mat vertices, faces;

    if (!loadOBJ("models/object.obj", vertices, faces)) {
        std::cout << "Failed to load model\n";
        return -1;
    }

    RapidTracker tracker;
    tracker.init(vertices, faces);

    cv::VideoCapture cap("data/video.mp4");

    if (!cap.isOpened()) return -1;

    cv::Mat frame;

    while (cap.read(frame)) {

        //  Step 1: edges
        cv::Mat edges = getEdges(frame);

        // 🔥 Step 2: validate contours (fix crash)
        if (!hasValidContours(edges)) {
            std::cout << "Skipping frame (no contours)\n";
            continue;
        }

        // 🔥 Step 3: RAPID tracking
        bool ok = tracker.track(edges);

        if (ok)
            std::cout << "Tracking OK\n";
        else
            std::cout << "Tracking failed\n";

        // debug
        cv::imshow("Edges", edges);
        cv::imshow("Frame", frame);

        if (cv::waitKey(30) == 27) break;
    }

    return 0;
}
