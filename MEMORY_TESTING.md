# Memory Leak Testing for test_vectors()

## Overview
This document describes various methods to test the `test_vectors()` function for memory leaks.

## Method 1: Custom Memory Tracker (memory_leak_test.cpp)

### Description
A custom memory tracking system that overrides global `new` and `delete` operators to monitor allocations.

### How to Build and Run
```bash
# Compile
g++ -std=c++20 -Wall -Wextra memory_leak_test.cpp -o memory_leak_test

# Run
./memory_leak_test
```

### What to Look For
- ✓ indicates no leaks detected
- ⚠️ indicates potential memory leaks
- Compare allocation/deallocation counts
- Check byte count differences

## Method 2: Valgrind (Linux/WSL)

### Prerequisites
```bash
# Install on Ubuntu/Debian
sudo apt-get install valgrind
```

### How to Run
```bash
# Compile with debug symbols
g++ -std=c++20 -g -Wall -Wextra hello.cpp -o hello

# Run with Valgrind
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./hello
```

### What to Look For
```
HEAP SUMMARY:
    in use at exit: 0 bytes in 0 blocks
  total heap usage: X allocs, X frees, Y bytes allocated

All heap blocks were freed -- no leaks are possible
```

## Method 3: AddressSanitizer (ASan)

### How to Build and Run
```bash
# Compile with AddressSanitizer
g++ -std=c++20 -g -fsanitize=address -fno-omit-frame-pointer hello.cpp -o hello_asan

# Run
./hello_asan
```

### What to Look For
- ASan will report any memory leaks at program exit
- Look for "Direct leak" or "Indirect leak" messages
- If no leaks, you'll see clean exit

## Method 4: Visual Studio Memory Diagnostics (Windows)

### How to Use
1. Open the project in Visual Studio
2. Debug → Performance Profiler
3. Select "Memory Usage"
4. Start debugging
5. Take snapshots before/after calling `test_vectors()`
6. Compare heap differences

## Method 5: Dr. Memory (Windows)

### Installation
Download from https://drmemory.org/

### How to Run
```powershell
# Compile with debug info
g++ -std=c++20 -g hello.cpp -o hello.exe

# Run with Dr. Memory
drmemory.exe -- hello.exe
```

## Expected Results for test_vectors()

The `test_vectors()` function uses:
1. **C-style array**: Stack-allocated, no heap memory
2. **std::vector**: Heap-allocated but automatically managed

### Expected Behavior
- **No memory leaks** should be detected
- `std::vector` automatically frees its memory in the destructor
- All allocations should be matched with deallocations

### Potential Issues to Watch For
1. Storing pointers in vectors without proper cleanup
2. Circular references with vectors of smart pointers
3. Exception safety (memory freed even if exception thrown)

## Additional Testing Tips

### Test with Multiple Iterations
```cpp
for (int i = 0; i < 1000; ++i) {
    test_vectors();
}
```
If there's a leak, it will accumulate and be more visible.

### Test with Larger Data
```cpp
std::vector<int> large_vec(1000000, 42);
```
Larger allocations make leaks easier to detect.

### Check Vector Capacity vs Size
```cpp
std::cout << "Size: " << vec.size() << std::endl;
std::cout << "Capacity: " << vec.capacity() << std::endl;
```
Understanding capacity helps understand memory usage patterns.

## Conclusion

The `test_vectors()` function in [hello.cpp](hello.cpp) should **NOT** have memory leaks because:
- C-style arrays are stack-allocated
- `std::vector` uses RAII (Resource Acquisition Is Initialization)
- All heap memory is automatically freed when the vector is destroyed

However, using the tools above ensures this remains true as the code evolves.
