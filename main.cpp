#include <iostream>
#include "matrix_lib.hpp"

int main() {
    Matrix m(2, 3);

    m.at(0, 0) = 1;
    m.at(0, 1) = 2;
    m.at(0, 2) = 3;

    m.at(1, 0) = 4;
    m.at(1, 1) = 5;
    m.at(1, 2) = 6;

    Vector v;

    v.pushback(10);
    v.pushback(20);
    v.pushback(30);

    Vector result = m.multiply(v);

    std::cout << "Result: ";

    for (int i = 0; i < result.get_size(); i++) {
        std::cout << result.at(i) << ' ';
    }

    std::cout << '\n';

    return 0;
}
