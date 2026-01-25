#include <iostream>
#include <string>
#include <vector>

// ============================================================================
// Simple Test Runner for test_vectors()
// ============================================================================

int test_vectors() {
    // C-style array (stack allocated - no heap memory)
    int arr[5] = {1, 2, 3, 4, 5};
    std::cout << "Array element: " << arr[2] << std::endl;

    // std::vector (dynamic array - uses heap)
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

// Test with multiple iterations to amplify potential leaks
void stress_test_vectors(int iterations) {
    std::cout << "\nRunning test_vectors() " << iterations << " times..." << std::endl;
    for (int i = 0; i < iterations; ++i) {
        test_vectors();
    }
    std::cout << "Completed " << iterations << " iterations" << std::endl;
}

// Test with large vectors
void test_large_vectors() {
    std::cout << "\nTesting with large vectors..." << std::endl;
    
    std::vector<int> large_vec(1000000, 42);
    std::cout << "Created vector with " << large_vec.size() << " elements" << std::endl;
    
    // Vector will be automatically freed here
}

// Test with nested vectors
void test_nested_vectors() {
    std::cout << "\nTesting with nested vectors..." << std::endl;
    
    std::vector<std::vector<int>> matrix;
    for (int i = 0; i < 100; ++i) {
        matrix.push_back(std::vector<int>(100, i));
    }
    
    std::cout << "Created " << matrix.size() << "x" << matrix[0].size() << " matrix" << std::endl;
    
    // All nested vectors will be automatically freed
}

int main() {
    std::cout << "============================================" << std::endl;
    std::cout << "Memory Leak Tests for test_vectors()" << std::endl;
    std::cout << "============================================" << std::endl;
    
    std::cout << "\n[Test 1] Basic test_vectors() call" << std::endl;
    std::cout << "--------------------------------------------" << std::endl;
    test_vectors();
    
    std::cout << "\n[Test 2] Stress test (1000 iterations)" << std::endl;
    std::cout << "--------------------------------------------" << std::endl;
    stress_test_vectors(1000);
    
    std::cout << "\n[Test 3] Large vector test" << std::endl;
    std::cout << "--------------------------------------------" << std::endl;
    test_large_vectors();
    
    std::cout << "\n[Test 4] Nested vectors test" << std::endl;
    std::cout << "--------------------------------------------" << std::endl;
    test_nested_vectors();
    
    std::cout << "\n============================================" << std::endl;
    std::cout << "All tests completed successfully!" << std::endl;
    std::cout << "If no memory errors were reported above," << std::endl;
    std::cout << "then test_vectors() has no memory leaks." << std::endl;
    std::cout << "============================================" << std::endl;
    
    return 0;
}
