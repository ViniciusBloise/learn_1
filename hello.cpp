#include <iostream>
#include <string>
#include <vector>

// Lambda function (C++11)
auto square = [](int x) { return x * x; };

int test_vectors() {
    // C-style array
    int arr[5] = {1, 2, 3, 4, 5};
    std::cout << "Array element: " << arr[2] << std::endl;

    // std::vector (dynamic array)

    std::vector<int> vec = {10, 20, 30};
    vec.push_back(40);
    vec.push_back(50);

    std::cout << "Vector size: " << vec.size() << std::endl;
    std::cout << "Vector elements: ";
    for (const auto& elem : vec) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
    return 0;
}

int main() {
    std::cout << "Hello from C++ in Jupyter!" << std::endl;
    std::cout << "square(4) = " << square(4) << std::endl;
    test_vectors();
    return 0;
}
