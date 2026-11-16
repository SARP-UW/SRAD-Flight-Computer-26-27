
#ifndef MATRIX_H
#define MATRIX_H

#include <stdint.h>

// Maximum number of rows or columns supported.
#define MATRIX_MAX_DIM 4

// Threshold used to detect singular matrices.
#define MATRIX_SINGULAR_EPSILON 1.0e-6f

// Status codes returned by matrix operations.
typedef enum {
    MATRIX_OK,
    MATRIX_INVALID_DIMENSIONS,
    MATRIX_SINGULAR,
    MATRIX_INVALID_POINTER,
    MATRIX_NOT_VECTOR
} MatrixStatus;

// All matrices are stored as contiguous, row-major float arrays.
// Element (row, col) is accessed using A[row * cols + col].

MatrixStatus matrix_zero(float *A, uint8_t rows, uint8_t cols);

MatrixStatus matrix_identity(float *A, uint8_t size);

MatrixStatus matrix_copy(const float *source,
                         float *destination,
                         uint8_t rows,
                         uint8_t cols);

MatrixStatus matrix_add(const float *A,
                        const float *B,
                        float *result,
                        uint8_t rows,
                        uint8_t cols);

MatrixStatus matrix_subtract(const float *A,
                             const float *B,
                             float *result,
                             uint8_t rows,
                             uint8_t cols);

MatrixStatus matrix_multiply(const float *A,
                             const float *B,
                             float *result,
                             uint8_t rows_A,
                             uint8_t cols_A,
                             uint8_t cols_B);

MatrixStatus matrix_scale(const float *A,
                          float scalar,
                          float *result,
                          uint8_t rows,
                          uint8_t cols);

MatrixStatus matrix_transpose(const float *A,
                              float *result,
                              uint8_t rows,
                              uint8_t cols);

MatrixStatus matrix_inverse(const float *A,
                            float *inverse,
                            uint8_t size);

#endif