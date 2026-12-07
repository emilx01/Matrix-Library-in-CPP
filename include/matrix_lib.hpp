#pragma once

class Vector;

class Matrix {
private:
    int rows;
    int cols;
    int* elements;

public:
    Matrix(int rows, int cols);
    ~Matrix();

    Matrix(const Matrix&) = delete;
    Matrix& operator=(const Matrix&) = delete;

    int get_rows() const { return rows; }
    int get_cols() const { return cols; }

    Vector multiply(const Vector& vec) const;
    Vector multiply_gpu(const Vector& vec) const;

    int& at(int r, int c) {
       return elements[r * cols + c];
    }

    const int& at(int r, int c) const {
        return elements[r * cols + c];
    }

    const int* data() const {
        return elements;
    }
};

class Vector {
private:
    int* elements;
    int size;
    int capacity;

    void reallocate(int new_capacity);

public:
    Vector();
    ~Vector();

    Vector(Vector&& other) noexcept;
    Vector& operator=(Vector&& other) noexcept;

    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;

    int& at(int index) {
        return elements[index];
    }

    const int& at(int index) const {
        return elements[index];
    }

    const int* data() const {
        return elements;
    }

    int get_size() const { return size; }
    int get_capacity() const { return capacity; }

    void pushback(int value);
    void popback();
};
