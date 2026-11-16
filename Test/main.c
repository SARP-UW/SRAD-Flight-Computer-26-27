/*
 * Host-side tests for matrix.c
 *
 * Build:
 *   cc -std=c99 -Wall -Wextra -Wpedantic -Werror \
 *      matrix.c matrix_test.c -lm -o matrix_test
 *
 * Run:
 *   ./matrix_test
 *
 * These tests use only the public API in matrix.h. They are intended to run
 * on a development computer, not as part of the STM32 firmware image.
 */

#include "matrix.h"

#include <math.h>
#include <stddef.h>
#include <stdio.h>

int main () {
    float matrix1[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    float matrix2[9] = {9, 8, 7, 6, 5, 4, 3, 2, 1};

    matrix_transpose(matrix1, matrix1, 3, 3);

    for (int i = 0; i < 9; i++) {
        printf("%f ", matrix1[i]);
    }

    printf("\n");
}