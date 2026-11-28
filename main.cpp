#include <iostream>

int main() {
    try {
        std::cout << "Hello, from FDApp!\n";
    } catch (...) {
        return 1;
    }
    return 0;
}
