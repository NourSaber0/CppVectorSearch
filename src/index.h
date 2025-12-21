#ifndef INDEX_H
#define INDEX_H

#include <vector>

float euclidean_distance(const std::vector<float>& v1, const std::vector<float>& v2);

class VectorIndex {
    private:std::vector<std::vector<float>> database;
    public:
    void add_vector(const std::vector<float>& vec);
    std::vector<float> get_vector(int index);
    std::vector<std::pair<int, float>> search(const std::vector<float>& query, int k);
    void save(const std::string& filename);
    void load(const std::string& filename);
};

#endif