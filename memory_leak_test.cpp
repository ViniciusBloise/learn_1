// ============================================================================
// Memory Leak Testing for test_vectors() Function
//
// NOTE: This program uses ASCII characters ([OK], [WARNING]) for better
// PowerShell compatibility. If you want to use Unicode characters (✓, ⚠️),
// run this command in PowerShell first:
//   [Console]::OutputEncoding = [System.Text.Encoding]::UTF8
// ============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cstdlib>

// ============================================================================
// Memory Tracking System
// ============================================================================

size_t total_allocated = 0;
size_t total_deallocated = 0;
size_t allocation_count = 0;
size_t deallocation_count = 0;

// Override global new and delete to track allocations
void *operator new(size_t size)
{
    void *ptr = malloc(size);
    if (ptr)
    {
        total_allocated += size;
        allocation_count++;
    }
    return ptr;
}

void operator delete(void *ptr) noexcept
{
    if (ptr)
    {
        deallocation_count++;
        free(ptr);
    }
}

void operator delete(void *ptr, size_t size) noexcept
{
    if (ptr)
    {
        total_deallocated += size;
        deallocation_count++;
        free(ptr);
    }
}

// ============================================================================
// Memory Leak Checker Class
// ============================================================================

class MemoryLeakChecker
{
private:
    size_t start_allocated;
    size_t start_deallocated;
    size_t start_alloc_count;
    size_t start_dealloc_count;
    std::string test_name;

public:
    MemoryLeakChecker(const std::string &name) : test_name(name)
    {
        start_allocated = total_allocated;
        start_deallocated = total_deallocated;
        start_alloc_count = allocation_count;
        start_dealloc_count = deallocation_count;
        std::cout << "\n[" << test_name << "] Starting memory check..." << std::endl;
        std::cout << "  Initial allocations: " << start_alloc_count << std::endl;
        std::cout << "  Initial deallocations: " << start_dealloc_count << std::endl;
    }

    ~MemoryLeakChecker()
    {
        size_t end_allocated = total_allocated;
        size_t end_deallocated = total_deallocated;
        size_t end_alloc_count = allocation_count;
        size_t end_dealloc_count = deallocation_count;

        size_t net_allocated = end_allocated - start_allocated;
        size_t net_deallocated = end_deallocated - start_deallocated;
        size_t net_alloc_count = end_alloc_count - start_alloc_count;
        size_t net_dealloc_count = end_dealloc_count - start_dealloc_count;

        std::cout << "\n[" << test_name << "] Memory check results:" << std::endl;
        std::cout << "  Allocations made: " << net_alloc_count << std::endl;
        std::cout << "  Deallocations made: " << net_dealloc_count << std::endl;
        std::cout << "  Bytes allocated: " << net_allocated << std::endl;
        std::cout << "  Bytes deallocated: " << net_deallocated << std::endl;

        if (net_alloc_count != net_dealloc_count)
        {
            std::cout << "  ⚠️  WARNING: Allocation/Deallocation count mismatch!" << std::endl;
            std::cout << "  Potential memory leak detected!" << std::endl;
        }
        else
        {
            std::cout << "  ✓ Allocation/Deallocation counts match" << std::endl;
        }

        if (net_allocated != net_deallocated)
        {
            std::cout << "  ⚠️  WARNING: Byte count mismatch!" << std::endl;
            std::cout << "  Leak size: " << (net_allocated - net_deallocated) << " bytes" << std::endl;
        }
        else
        {
            std::cout << "  ✓ All allocated memory was freed" << std::endl;
        }
    }
};

// ============================================================================
// Test Vectors Function (from hello.cpp)
// ============================================================================

int test_vectors()
{
    // C-style array (stack allocated - no heap memory)
    int arr[5] = {1, 2, 3, 4, 5};
    std::cout << "Array element: " << arr[2] << std::endl;

    // std::vector (dynamic array - uses heap)
    std::vector<int> vec = {10, 20, 30};
    vec.push_back(40);
    vec.push_back(50);

    std::cout << "Vector size: " << vec.size() << std::endl;
    std::cout << "Vector elements: ";
    for (const auto &elem : vec)
    {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
    return 0;
}

// ============================================================================
// Test Functions with Potential Memory Leaks
// ============================================================================

void test_vectors_with_leak()
{
    std::cout << "\n--- Test with intentional memory leak ---" << std::endl;

    // Intentionally create a leak for testing
    int *leaked_memory = new int[100];
    leaked_memory[0] = 42;

    test_vectors();

    // Intentionally not deleting: delete[] leaked_memory;
}

void test_vectors_with_raw_pointer()
{
    std::cout << "\n--- Test with raw pointer (properly freed) ---" << std::endl;

    int *raw_ptr = new int[100];
    raw_ptr[0] = 42;

    test_vectors();

    delete[] raw_ptr; // Properly cleaned up
}

void test_vectors_with_smart_pointer()
{
    std::cout << "\n--- Test with smart pointer (automatic cleanup) ---" << std::endl;

    auto smart_ptr = std::make_unique<int[]>(100);
    smart_ptr[0] = 42;

    test_vectors();

    // Automatically cleaned up when smart_ptr goes out of scope
}

void test_vectors_with_nested_vectors()
{
    std::cout << "\n--- Test with nested vectors ---" << std::endl;

    std::vector<std::vector<int>> matrix;
    for (int i = 0; i < 10; ++i)
    {
        matrix.push_back(std::vector<int>(100, i));
    }

    test_vectors();

    // All vectors automatically cleaned up
}

// ============================================================================
// Main Test Runner
// ============================================================================

int main()
{
    std::cout << "=" << std::string(70, '=') << std::endl;
    std::cout << "Memory Leak Testing for test_vectors() Function" << std::endl;
    std::cout << "=" << std::string(70, '=') << std::endl;

    // Test 1: Basic test_vectors() function
    {
        MemoryLeakChecker checker("Test 1: Basic test_vectors()");
        test_vectors();
    }

    // Test 2: test_vectors() with raw pointer (properly freed)
    {
        MemoryLeakChecker checker("Test 2: With raw pointer (no leak)");
        test_vectors_with_raw_pointer();
    }

    // Test 3: test_vectors() with smart pointer
    {
        MemoryLeakChecker checker("Test 3: With smart pointer");
        test_vectors_with_smart_pointer();
    }

    // Test 4: test_vectors() with nested vectors
    {
        MemoryLeakChecker checker("Test 4: With nested vectors");
        test_vectors_with_nested_vectors();
    }

    // Test 5: test_vectors() with intentional leak
    {
        MemoryLeakChecker checker("Test 5: With intentional leak");
        test_vectors_with_leak();
    }

    std::cout << "\n"
              << std::string(70, '=') << std::endl;
    std::cout << "Overall Memory Statistics:" << std::endl;
    std::cout << "  Total allocations: " << allocation_count << std::endl;
    std::cout << "  Total deallocations: " << deallocation_count << std::endl;
    std::cout << "  Total bytes allocated: " << total_allocated << std::endl;
    std::cout << "  Total bytes deallocated: " << total_deallocated << std::endl;

    if (allocation_count != deallocation_count)
    {
        std::cout << "\n⚠️  MEMORY LEAK DETECTED!" << std::endl;
        std::cout << "  Unmatched allocations: " << (allocation_count - deallocation_count) << std::endl;
    }
    else
    {
        std::cout << "\n✓ No memory leaks detected overall" << std::endl;
    }
    std::cout << "=" << std::string(70, '=') << std::endl;

    return 0;
}
