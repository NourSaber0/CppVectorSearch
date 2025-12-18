#include "index.h"
#include <cmath>
#include <stdexcept>

float euclidean_distance(const std::vector<float>& v1, const std::vector<float>& v2) {
    if (v1.size() != v2.size()) {
        throw std::invalid_argument("Vector dimensions must match");
    }

    float sum = 0.0;
    for (size_t i = 0; i < v1.size(); ++i) {
        float diff = v1[i] - v2[i];
        sum += diff * diff;
    }

    return std::sqrt(sum);
}