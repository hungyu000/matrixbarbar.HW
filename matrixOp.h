#ifndef MATRIXOP_H
#define MATRIXOP_H


float det2x2(float* matrix);
float det3x3(float* matrix);
float*Adjoint(float* matrix, int size);
float* Inverse(float* matrix, int size);

float* matrixTranspose(float* matrix, int rows, int cols);
float* matrixAddition(float* matrixA, float* matrixB, int rows, int cols);

float* matrixMultiplication(float* matrixA, float* matrixB, int rowsA, int colsA, int rowsB, int colsB);
float*matrixElementWiseMultiplication(float* matrixA, float* matrixB, int rows, int cols);

float*pseudoInverse(float* matrix, int rows, int cols);
#endif // MATRIXOP_H