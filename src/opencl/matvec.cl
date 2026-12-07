__kernel void matrix_vector(
    __global const int* A,
    __global const int* x,
    __global int* y,
    const int rows,
    const int cols
) {
    int row = get_global_id(0);

    if (row >= rows) return;

    int sum = 0;

    for (int c = 0; c < cols; c++) {
        sum += A[row * cols + c] * x[c];
    }

    y[row] = sum;
}

