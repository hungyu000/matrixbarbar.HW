
#include "matrixOp.h"
#include <stdlib.h>

// 計算偽逆矩陣
float* pseudoInverse(float* matrix, int rows, int cols)
{
    if (matrix == NULL || rows <= 0 || cols <= 0)
        return NULL;

    int size = (rows >= cols) ? cols : rows;

    if (size != 2 && size != 3)
        return NULL;

    // 建立轉置矩陣
    float* AT = malloc(
        (size_t)rows * cols * sizeof(float)
    );

    if (AT == NULL)
        return NULL;

    // 計算 A 的轉置矩陣
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            AT[j * rows + i] = matrix[i * cols + j];
        }
    }

    float* product = NULL;
    float* inv = NULL;
    float* result = NULL;

    if (rows >= cols)
    {
        // A^T * A
        product = matrixMultiplication(
            AT, matrix, cols, rows, rows, cols
        );

        if (product != NULL)
            inv = Inverse(product, cols);

        // (A^T * A)^(-1) * A^T
        if (inv != NULL)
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

        if (product != NULL)
            inv = Inverse(product, rows);

        // A^T * (A * A^T)^(-1)
        if (inv != NULL)
            result = matrixMultiplication(
                AT, inv, cols, rows, rows, rows
            );
    }

    // 釋放暫存矩陣
    free(AT);
    free(product);
    free(inv);

    return result;
}
