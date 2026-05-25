#include "model_loader.h"
#include <fstream>
#include <sstream>

bool loadOBJ(const std::string& path, cv::Mat& vertices, cv::Mat& faces) {
    std::ifstream file(path);
    if (!file.is_open()) return false;

    std::vector<cv::Point3f> v;
    std::vector<cv::Vec3i> f;

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string type;
        iss >> type;

        if (type == "v") {
            float x, y, z;
            iss >> x >> y >> z;
            v.emplace_back(x, y, z);
        } 
        else if (type == "f") {
            int a, b, c;
            iss >> a >> b >> c;
            f.emplace_back(a-1, b-1, c-1);
        }
    }

     
    vertices = cv::Mat(v).clone();
    faces = cv::Mat(f).clone();

    return true;
}