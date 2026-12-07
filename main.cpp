#include <iostream>
#include <exception>
#include "matrix_lib.hpp"

void test_multiplication(int rows, int cols) {
    Matrix m(rows, cols);
    Vector v;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            m.at(r, c) = r + c + 1;
        }
    }

    for (int i = 0; i < cols; i++) {
        v.pushback(i + 1);
    }

    Vector cpu = m.multiply(v);
    Vector gpu = m.multiply_gpu(v);

    bool match = cpu.get_size() == gpu.get_size();

    for (int i = 0; match && i < cpu.get_size(); i++) {
        if (cpu.at(i) != gpu.at(i)) {
            match = false;
        }
    }

    std::cout << rows << "x" << cols << ": "
              << (match ? "PASS" : "FAIL") << '\n';
    
    for (int i = 0; i < cpu.get_size(); i++) {
        if (match) {
            std::cout << cpu.at(i) << " ";
        } else {
            std::cout << "Results don't match\n";
            break;
        }
    }
    std::cout << "\n";
}

int main() {
    try {
        test_multiplication(2, 3);
        test_multiplication(3, 3);
        test_multiplication(4, 5);
        test_multiplication(16, 32);
        test_multiplication(100, 100);
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
