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

    return 0;
}