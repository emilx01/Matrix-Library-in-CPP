#pragma once

class Vector;

class Matrix {
private:
    int rows;
    int cols;
    int* data;

public:
    Matrix(int rows, int cols);
    ~Matrix();

    Matrix(const Matrix&) = delete;
    Matrix& operator=(const Matrix&) = delete;

    int get_rows() const { return rows; }
    int get_cols() const { return cols; }

    Vector multiply(const Vector& vec) const;

    int& at(int r, int c) {
       return data[r * cols + c];
    }

    const int& at(int r, int c) const {
        return data[r * cols + c];
    }
};

class Vector {
private:
    int* data;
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
        return data[index];
    }

    const int& at(int index) const {
        return data[index];
    }

    int get_size() const { return size; }
    int get_capacity() const { return capacity; }

    void pushback(int value);
    void popback();
};
