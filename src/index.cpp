#include "index.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <fstream> 
#include <iostream>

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

void VectorIndex::add_vector(const std::vector<float>& vec) {
    database.push_back(vec);
}
std::vector<float> VectorIndex::get_vector(int index) {
    if (index < 0 || index >= database.size()) {
        throw std::out_of_range("Index out of range");
    }
    return database[index];
}
std::vector<std::pair<int, float>> VectorIndex::search(const std::vector<float>& query, int k) {
    std::vector<std::pair<int, float>> candidates;
    
    for (int i = 0; i < database.size(); ++i) {
        float dist = euclidean_distance(query, database[i]);
        candidates.push_back({i, dist}); 
    }
    // tells std::sort to sort based on the second element of the pair (the distance)
    std::sort(candidates.begin(), candidates.end(), [](const std::pair<int, float>& a, const std::pair<int, float>& b) {
        return a.second < b.second; 
    });

    if (k < candidates.size()) {
        candidates.resize(k);
    }

    return candidates;
}
void VectorIndex::save(const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);
    
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file for writing: " + filename);
    }

    // 1. Write the Header
    // We need to know how many vectors we have, and how big each one is.
    size_t num_vectors = database.size();
    size_t dim = (num_vectors > 0) ? database[0].size() : 0;

    file.write(reinterpret_cast<const char*>(&num_vectors), sizeof(num_vectors));
    file.write(reinterpret_cast<const char*>(&dim), sizeof(dim));

    // 2. Write the Data
    for (const auto& vec : database) {
        file.write(reinterpret_cast<const char*>(vec.data()), dim * sizeof(float));
    }

    file.close();
    std::cout << "Index saved to " << filename << std::endl;
}

void VectorIndex::load(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file for reading: " + filename);
    }

    // 1. Read the Header
    size_t num_vectors;
    size_t dim;

    file.read(reinterpret_cast<char*>(&num_vectors), sizeof(num_vectors));
    file.read(reinterpret_cast<char*>(&dim), sizeof(dim));

    // 2. Prepare Memory
    database.clear();
    database.reserve(num_vectors);

    // 3. Read the Data
    for (size_t i = 0; i < num_vectors; ++i) {
        std::vector<float> vec(dim);
        file.read(reinterpret_cast<char*>(vec.data()), dim * sizeof(float));
        database.push_back(vec);
    }

    file.close();
}