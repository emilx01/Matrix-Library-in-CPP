#include "matrix_lib.hpp"

Matrix::Matrix(int rows, int cols) {
    this->rows = rows;
    this->cols = cols;

    data = new int[rows * cols]{};

}

Matrix::~Matrix() {
    delete[] data;
}

Vector Matrix::multiply(const Vector& vec) const {
    if (cols != vec.get_size()) {
        throw "Matrix columns must equal vector size";
    }

    Vector result;

    for (int r = 0; r < rows; r++) {
        int sum = 0;

        for (int c = 0; c < cols; c++) {
            sum += data[r * cols + c] * vec.at(c);
        }

        result.pushback(sum);
    }

    return result;
}

Vector::Vector() {
    data = nullptr;
    size = 0;
    capacity = 0;
}

Vector::~Vector() {
    delete[] data;
}

Vector::Vector(Vector&& other) noexcept {
    data = other.data;
    size = other.size;
    capacity = other.capacity;

    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
}

Vector& Vector::operator=(Vector&& other) noexcept {
    if (this != &other) {
        delete[] data;

        data = other.data;
        size = other.size;
        capacity = other.capacity;

        other.data = nullptr;
        other.size = 0;
        other.capacity = 0;
    }

    return *this;
}

void Vector::reallocate(int new_capacity) {
    int* new_block = new int[new_capacity]{};

    for (int i = 0; i < size; i++) {
        new_block[i] = data[i];
    }

    delete[] data;

    data = new_block;
    capacity = new_capacity;
}

void Vector::pushback(int value) {
    if (size == capacity) {
        int new_capacity = (capacity == 0) ? 4 : capacity * 2;
        reallocate(new_capacity);
    }

    data[size] = value;
    size++;
}

void Vector::popback() {
    if (size == 0) {
        return;
    }

    size--;

    if (capacity > 4 && size <= capacity / 4) {
        reallocate(capacity / 2);
    }
}
