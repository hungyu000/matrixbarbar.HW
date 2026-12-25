#include "matrixOp.h"
#include <stdlib.h>
#include <math.h>
float* matrixAddition(float* matrixA, float* matrixB, int rows, int cols) {
    if (matrixA == NULL || matrixB == NULL || rows <= 0 || cols <= 0) {
        return NULL;
    }

    size_t total = (size_t)rows * (size_t)cols;
    float* result = (float*)malloc(total * sizeof(float));
    if (result == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < total; i++) {
        result[i] = matrixA[i] + matrixB[i];
    }

    return result;
}


