#include "matrixOp.h"
#include <stdlib.h>
#include <math.h>
float* matrixAddition(float* matrixA, float* matrixB, int rows, int cols) {
    if (matrixA == NULL || matrixB == NULL || rows <= 0 || cols <= 0) {
        return NULL;
    }

    float* result = (float*)malloc((size_t)rows * (size_t)cols * sizeof(float));
    if (result == NULL) {
        return NULL;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[j * rows + i] = matrix[i * cols + j];
        }
    }

    return result;
}
