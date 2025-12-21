#include <iostream>
#include <vector>
#include "src/index.h"  

int main() {
    std::vector<float> vec_cat = {0.5, 0.8, 0.1};
    
    std::vector<float> vec_dog = {0.6, 0.7, 0.2};
    
    std::vector<float> vec_car = {0.1, 0.1, 0.9};

    float dist_cat_dog = euclidean_distance(vec_cat, vec_dog);
    float dist_cat_car = euclidean_distance(vec_cat, vec_car);

    std::cout << "Distance (Cat vs Dog): " << dist_cat_dog << std::endl;
    std::cout << "Distance (Cat vs Car): " << dist_cat_car << std::endl;

    if (dist_cat_dog < dist_cat_car) {
        std::cout << "Result: A Cat is more similar to a Dog than a Car." << std::endl;
    }
    VectorIndex index;
    index.add_vector(vec_cat);
    index.add_vector(vec_dog);
    index.add_vector(vec_car);
    std::vector<float> query = {0.55, 0.75, 0.15};
    std::vector<std::pair<int, float>> res = index.search(query, 2);
    for (const auto& pair : res) {
        std::cout << "Index: " << pair.first << ", Distance: " << pair.second << std::endl;
    }
    index.save("vector_index.bin");
    index.load("vector_index.bin");
    for (std::size_t i = 0; i < 3; ++i) {
        std::vector<float> vec = index.get_vector(i);
        std::cout << "Vector at index " << i << ": ";
        for (float val : vec) {
            std::cout << val << " ";
        }
        std::cout << std::endl;
    }
    return 0;
}