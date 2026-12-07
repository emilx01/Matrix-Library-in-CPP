# Matrix Library in C++

A C++ matrix and vector library featuring CPU-based and GPU-accelerated matrix-vector multiplication using OpenCL.

## Features

- Dynamically allocated matrices and vectors.
- Matrix-vector multiplication on the CPU.
- GPU-accelerated matrix-vector multiplication using OpenCL.
- Manual memory management for matrix and vector classes.
- Move semantics for the Vector class.
- Dimension validation.
- CPU/GPU result comparison to verify correctness.

## Project Structure

```text
matrix_library_in_cpp/
├── CMakeLists.txt
├── include/
│   └── matrix_lib.hpp
├── src/
│   ├── matrix_lib.cpp
│   └── opencl/
│       └── matvec.cl
├── main.cpp
└── README.md
```

## Requirements

- C++20 compatible compiler
- CMake 3.16 or newer
- OpenCL headers and development libraries
- OpenCL-compatible GPU and driver

## Build and Run

Configure the project:

```bash
cmake -S . -B build
```

Build:

```bash
cmake --build build
```

Run:

```bash
./build/app
```

## How It Works

The library implements two matrix-vector multiplication methods:

**CPU:** Performs multiplication using nested loops, calculating each output element as the dot product of a matrix row and the input vector.

**GPU:** Uses OpenCL to execute the multiplication in parallel. Each GPU work-item processes one matrix row and calculates its corresponding output element.

The OpenCL kernel is located in `src/opencl/matvec.cl`.

## Testing

The application compares CPU and GPU results to verify correctness.

Tests include matrices of different dimensions:

- 2 × 3
- 3 × 3
- 4 × 5
- 16 × 32
- 100 × 100

A test passes when all corresponding CPU and GPU output elements match.

## Usage Example

```cpp
Vector cpu_result = matrix.multiply(vector);
Vector gpu_result = matrix.multiply_gpu(vector);
```

Both methods return a `Vector` containing the multiplication result.

