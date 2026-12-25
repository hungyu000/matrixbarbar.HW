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

float* matrixMultiplication(float* matrixA, float* matrixB, int rowsA, int colsA, int rowsB, int colsB) {
    if (matrixA == NULL || matrixB == NULL ||
        rowsA <= 0 || colsA <= 0 || rowsB <= 0 || colsB <= 0 ||
        colsA != rowsB) {
        return NULL;
    }

    size_t total = (size_t)rowsA * (size_t)colsB;
    float* result = (float*)malloc(total * sizeof(float));
    if (result == NULL) {
        return NULL;
    }

    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            float sum = 0.0f;
            for (int k = 0; k < colsA; k++) {
                sum += matrixA[(size_t)i * (size_t)colsA + (size_t)k] *
                       matrixB[(size_t)k * (size_t)colsB + (size_t)j];
            }
            result[(size_t)i * (size_t)colsB + (size_t)j] = sum;
        }
    }

    return result;
}
