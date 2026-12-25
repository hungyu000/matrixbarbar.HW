#include "matrixOp.h"
#include <stdlib.h>

float* matrixElementWiseMultiplication(float* matrixA, float* matrixB, int rows, int cols) {
    if (matrixA == NULL || matrixB == NULL || rows <= 0 || cols <= 0) {
        return NULL;
    }

    size_t total = (size_t)rows * (size_t)cols;
    float* result = (float*)malloc(total * sizeof(float));
    if (result == NULL) {
        return NULL;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            size_t idx = (size_t)i * (size_t)cols + (size_t)j;
            result[idx] = matrixA[idx] * matrixB[idx];
        }
    }

    return result;
}
