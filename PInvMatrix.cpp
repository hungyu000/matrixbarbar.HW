
#include "matrixOp.h"
#include <cstdlib>

float* pseudoInverse(float* matrix, int rows, int cols)
{
    if (matrix == nullptr || rows <= 0 || cols <= 0)
        return nullptr;

    int size = (rows >= cols) ? cols : rows;

    if (size != 2 && size != 3)
        return nullptr;

    // 建立轉置矩陣
    float* AT = (float*)malloc(
        (size_t)rows * cols * sizeof(float)
    );

    if (AT == nullptr)
        return nullptr;

    // 計算 A 的轉置矩陣
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            AT[j * rows + i] = matrix[i * cols + j];
        }
    }

    float* product = nullptr;
    float* inv = nullptr;
    float* result = nullptr;

    if (rows >= cols)
    {
        // A^T * A
        product = matrixMultiplication(
            AT, matrix, cols, rows, rows, cols
        );

        if (product != nullptr)
            inv = Inverse(product, cols);

        // (A^T * A)^(-1) * A^T
        if (inv != nullptr)
            result = matrixMultiplication(
                inv, AT, cols, cols, cols, rows
            );
    }
    else
    {
        // A * A^T
        product = matrixMultiplication(
            matrix, AT, rows, cols, cols, rows
        );

        if (product != nullptr)
            inv = Inverse(product, rows);

        // A^T * (A * A^T)^(-1)
        if (inv != nullptr)
            result = matrixMultiplication(
                AT, inv, cols, rows, rows, rows
            );
    }

    // 釋放暫存矩陣
    free(AT);
    free(product);
    delete[] inv;

    return result;
}
