#define CL_HPP_ENABLE_EXCEPTIONS
#define CL_HPP_TARGET_OPENCL_VERSION 300
#include <CL/opencl.hpp>

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "matrix_lib.hpp"

Matrix::Matrix(int rows, int cols)
    : rows(rows), cols(cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument(
            "Matrix dimensions must be positive"
        );
    }
    elements = new int[rows * cols]{};
}

Matrix::~Matrix() {
    delete[] elements;
}

Vector Matrix::multiply(const Vector& vec) const {
    if (cols != vec.get_size()) {
        throw "Matrix columns must equal vector size";
    }

    Vector result;

    for (int r = 0; r < rows; r++) {
        int sum = 0;

        for (int c = 0; c < cols; c++) {
            sum += elements[r * cols + c] * vec.at(c);
        }

        result.pushback(sum);
    }

    return result;
}

Vector Matrix::multiply_gpu(const Vector& vec) const {
    if (cols != vec.get_size()) {
        throw std::invalid_argument(
            "Matrix columns must equal vector size"
        );
    }

    try {
        std::vector<cl::Platform> platforms;
        cl::Platform::get(&platforms);

        if (platforms.empty()) {
            throw std::runtime_error("No OpenCL platforms found");
        }

        cl::Platform platform = platforms.front();

        std::vector<cl::Device> devices;
        platform.getDevices(CL_DEVICE_TYPE_GPU, &devices);

        if (devices.empty()) {
            throw std::runtime_error("No GPU devices found");
        }

        cl::Device device = devices.front();

        cl::Context context(device);
        cl::CommandQueue queue(context, device);

        cl::Buffer bufferA(
            context,
            CL_MEM_READ_ONLY,
            rows * cols * sizeof(int)
        );

        cl::Buffer bufferX(
            context,
            CL_MEM_READ_ONLY,
            vec.get_size() * sizeof(int)
        );

        cl::Buffer bufferY(
            context,
            CL_MEM_WRITE_ONLY,
            rows * sizeof(int)
        );

        queue.enqueueWriteBuffer(
            bufferA, CL_TRUE, 0,
            rows * cols * sizeof(int),
            elements
        );

        queue.enqueueWriteBuffer(
            bufferX, CL_TRUE, 0,
            vec.get_size() * sizeof(int),
            vec.data()
        );

        std::ifstream file(MATVEC_KERNEL_PATH);

        if (!file.is_open()) {
            throw std::runtime_error("Failed to open matvec.cl");
        }

        std::stringstream source_stream;
        source_stream << file.rdbuf();

        std::string source = source_stream.str();

        cl::Program program(context, source);

        try {
            program.build({device});
        } catch (const cl::Error&) {
            std::string log =
                program.getBuildInfo<CL_PROGRAM_BUILD_LOG>(device);

            throw std::runtime_error(
                "Kernel compilation failed:\n" + log
            );
        }

        cl::Kernel kernel(program, "matrix_vector");

        kernel.setArg(0, bufferA);
        kernel.setArg(1, bufferX);
        kernel.setArg(2, bufferY);
        kernel.setArg(3, rows);
        kernel.setArg(4, cols);

        queue.enqueueNDRangeKernel(
            kernel,
            cl::NullRange,
            cl::NDRange(rows),
            cl::NullRange
        );

        std::vector<int> output(rows);

        queue.enqueueReadBuffer(
            bufferY,
            CL_TRUE,
            0,
            rows * sizeof(int),
            output.data()
        );

        Vector result;

        for (int value : output) {
            result.pushback(value);
        }

        return result;

    } catch (const cl::Error& e) {
        throw std::runtime_error(
            std::string("OpenCL error: ") +
            e.what() +
            " | Error code: " +
            std::to_string(e.err())
        );
    }
}

Vector::Vector() {
    elements = nullptr;
    size = 0;
    capacity = 0;
}

Vector::~Vector() {
    delete[] elements;
}

Vector::Vector(Vector&& other) noexcept {
    elements = other.elements;
    size = other.size;
    capacity = other.capacity;

    other.elements = nullptr;
    other.size = 0;
    other.capacity = 0;
}

Vector& Vector::operator=(Vector&& other) noexcept {
    if (this != &other) {
        delete[] elements;

        elements = other.elements;
        size = other.size;
        capacity = other.capacity;

        other.elements = nullptr;
        other.size = 0;
        other.capacity = 0;
    }

    return *this;
}

void Vector::reallocate(int new_capacity) {
    int* new_block = new int[new_capacity]{};

    for (int i = 0; i < size; i++) {
        new_block[i] = elements[i];
    }

    delete[] elements;

    elements = new_block;
    capacity = new_capacity;
}

void Vector::pushback(int value) {
    if (size == capacity) {
        int new_capacity = (capacity == 0) ? 4 : capacity * 2;
        reallocate(new_capacity);
    }

    elements[size] = value;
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
