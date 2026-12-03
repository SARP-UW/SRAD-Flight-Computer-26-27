#include "matrix.h"

#include <math.h>
#include <stddef.h>

// Check that matrix dimensions are valid.
static int valid_dimensions(uint8_t rows, uint8_t cols)
{
    return rows > 0 && rows <= MATRIX_MAX_DIM &&
           cols > 0 && cols <= MATRIX_MAX_DIM;
}

// Set every element of a matrix to zero.
MatrixStatus matrix_zero(float *A, uint8_t rows, uint8_t cols)
{
    if (A == NULL)
        return MATRIX_INVALID_POINTER;

    if (!valid_dimensions(rows, cols))
        return MATRIX_INVALID_DIMENSIONS;

    for (uint8_t i = 0; i < rows * cols; i++)
        A[i] = 0.0f;

    return MATRIX_OK;
}

// Set a square matrix to the identity matrix.
MatrixStatus matrix_identity(float *A, uint8_t size)
{
    if (A == NULL)
        return MATRIX_INVALID_POINTER;

    if (!valid_dimensions(size, size))
        return MATRIX_INVALID_DIMENSIONS;

    for (uint8_t i = 0; i < size; i++) {
        for (uint8_t j = 0; j < size; j++) {
            A[i * size + j] = (i == j) ? 1.0f : 0.0f;
        }
    }

    return MATRIX_OK;
}

// Copy one matrix into another.
MatrixStatus matrix_copy(const float *source,
                         float *destination,
                         uint8_t rows,
                         uint8_t cols)
{
    if (source == NULL || destination == NULL)
        return MATRIX_INVALID_POINTER;

    if (!valid_dimensions(rows, cols))
        return MATRIX_INVALID_DIMENSIONS;

    for (uint8_t i = 0; i < rows * cols; i++)
        destination[i] = source[i];

    return MATRIX_OK;
}

// Add two matrices.
MatrixStatus matrix_add(const float *A,
                        const float *B,
                        float *result,
                        uint8_t rows,
                        uint8_t cols)
{
    if (A == NULL || B == NULL || result == NULL)
        return MATRIX_INVALID_POINTER;

    if (!valid_dimensions(rows, cols))
        return MATRIX_INVALID_DIMENSIONS;

    for (uint8_t i = 0; i < rows * cols; i++)
        result[i] = A[i] + B[i];

    return MATRIX_OK;
}

// Subtract two matrices.
MatrixStatus matrix_subtract(const float *A,
                             const float *B,
                             float *result,
                             uint8_t rows,
                             uint8_t cols)
{
    if (A == NULL || B == NULL || result == NULL)
        return MATRIX_INVALID_POINTER;

    if (!valid_dimensions(rows, cols))
        return MATRIX_INVALID_DIMENSIONS;

    for (uint8_t i = 0; i < rows * cols; i++)
        result[i] = A[i] - B[i];

    return MATRIX_OK;
}

// Multiply two matrices.
MatrixStatus matrix_multiply(const float *A,
                             const float *B,
                             float *result,
                             uint8_t rows_A,
                             uint8_t cols_A,
                             uint8_t cols_B)
{
    if (A == NULL || B == NULL || result == NULL)
        return MATRIX_INVALID_POINTER;

    // A: rows_A x cols_A
    // B: cols_A x cols_B
    // Result: rows_A x cols_B
    if (!valid_dimensions(rows_A, cols_A) ||
        !valid_dimensions(cols_A, cols_B))
        return MATRIX_INVALID_DIMENSIONS;

    // Temporary storage allows result to alias A or B.
    float temporary[MATRIX_MAX_DIM * MATRIX_MAX_DIM] = {0.0f};

    for (uint8_t i = 0; i < rows_A; i++) {
        for (uint8_t j = 0; j < cols_B; j++) {
            float sum = 0.0f;

            for (uint8_t k = 0; k < cols_A; k++) {
                sum += A[i * cols_A + k] *
                       B[k * cols_B + j];
            }

            temporary[i * cols_B + j] = sum;
        }
    }

    for (uint8_t i = 0; i < rows_A * cols_B; i++)
        result[i] = temporary[i];

    return MATRIX_OK;
}

// Multiply a matrix by a scalar.
MatrixStatus matrix_scale(const float *A,
                          float scalar,
                          float *result,
                          uint8_t rows,
                          uint8_t cols)
{
    if (A == NULL || result == NULL)
        return MATRIX_INVALID_POINTER;

    if (!valid_dimensions(rows, cols))
        return MATRIX_INVALID_DIMENSIONS;

    for (uint8_t i = 0; i < rows * cols; i++)
        result[i] = A[i] * scalar;

    return MATRIX_OK;
}

// Transpose a matrix.
MatrixStatus matrix_transpose(const float *A,
                              float *result,
                              uint8_t rows,
                              uint8_t cols)
{
    if (A == NULL || result == NULL)
        return MATRIX_INVALID_POINTER;

    if (!valid_dimensions(rows, cols))
        return MATRIX_INVALID_DIMENSIONS;

    // Temporary storage allows in-place transpose.
    float temporary[MATRIX_MAX_DIM * MATRIX_MAX_DIM] = {0.0f};

    for (uint8_t i = 0; i < rows; i++) {
        for (uint8_t j = 0; j < cols; j++) {
            temporary[j * rows + i] = A[i * cols + j];
        }
    }

    for (uint8_t i = 0; i < rows * cols; i++)
        result[i] = temporary[i];

    return MATRIX_OK;
}

// Invert a square matrix using Gauss-Jordan elimination
// with partial pivoting.
MatrixStatus matrix_inverse(const float *A,
                            float *inverse,
                            uint8_t size)
{
    if (A == NULL || inverse == NULL)
        return MATRIX_INVALID_POINTER;

    if (!valid_dimensions(size, size))
        return MATRIX_INVALID_DIMENSIONS;

    float augmented[MATRIX_MAX_DIM][2 * MATRIX_MAX_DIM] = {{0.0f}};

    // Construct the augmented matrix [A | I].
    // Copying A first allows A and inverse to share storage.
    for (uint8_t i = 0; i < size; i++) {
        for (uint8_t j = 0; j < size; j++)
            augmented[i][j] = A[i * size + j];

        augmented[i][size + i] = 1.0f;
    }

    // Gauss-Jordan elimination.
    for (uint8_t col = 0; col < size; col++) {

        // Find the largest pivot in this column.
        uint8_t pivot_row = col;
        float largest = fabsf(augmented[col][col]);

        for (uint8_t row = col + 1; row < size; row++) {
            float candidate = fabsf(augmented[row][col]);

            if (candidate > largest) {
                largest = candidate;
                pivot_row = row;
            }
        }

        // Check for a singular or invalid pivot.
        if (!isfinite(largest) ||
            largest < MATRIX_SINGULAR_EPSILON)
            return MATRIX_SINGULAR;

        // Swap pivot rows if necessary.
        if (pivot_row != col) {
            for (uint8_t j = 0; j < 2 * size; j++) {
                float temp = augmented[col][j];
                augmented[col][j] = augmented[pivot_row][j];
                augmented[pivot_row][j] = temp;
            }
        }

        // Normalize the pivot row.
        float pivot = augmented[col][col];

        for (uint8_t j = 0; j < 2 * size; j++)
            augmented[col][j] /= pivot;

        // Eliminate all other entries in this column.
        for (uint8_t row = 0; row < size; row++) {
            if (row == col)
                continue;

            float factor = augmented[row][col];

            for (uint8_t j = 0; j < 2 * size; j++)
                augmented[row][j] -= factor * augmented[col][j];
        }
    }

    // Copy the inverse into the output.
    // Only write after the inversion has succeeded.
    for (uint8_t i = 0; i < size; i++) {
        for (uint8_t j = 0; j < size; j++)
            inverse[i * size + j] = augmented[i][size + j];
    }

    return MATRIX_OK;
}