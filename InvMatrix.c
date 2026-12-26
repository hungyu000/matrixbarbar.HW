
#include "matrixOp.h"
#include <stdlib.h>

// 計算 2x2 矩陣的行列式
float det2x2(float* matrix)
{
    return matrix[0] * matrix[3]
         - matrix[1] * matrix[2];
}

// 計算 3x3 矩陣的行列式
float det3x3(float* matrix)
{
    return matrix[0] *
           (matrix[4] * matrix[8] - matrix[5] * matrix[7])
         - matrix[1] *
           (matrix[3] * matrix[8] - matrix[5] * matrix[6])
         + matrix[2] *
           (matrix[3] * matrix[7] - matrix[4] * matrix[6]);
}

// 計算伴隨矩陣
float* Adjoint(float* matrix, int size)
{
    if (matrix == NULL || (size != 2 && size != 3))
        return NULL;

    float* adj = malloc(size * size * sizeof(float));

    // 檢查記憶體配置是否成功
    if (adj == NULL)
        return NULL;

    if (size == 2)
    {
        adj[0] = matrix[3];
        adj[1] = -matrix[1];
        adj[2] = -matrix[2];
        adj[3] = matrix[0];
    }
    else
    {
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                float minor[4];
                int k = 0;

                for (int r = 0; r < 3; r++)
                {
                    for (int c = 0; c < 3; c++)
                    {
                        if (r != i && c != j)
                        {
                            minor[k++] = matrix[r * 3 + c];
                        }
                    }
                }

                float sign = ((i + j) % 2 == 0)
                           ? 1.0f : -1.0f;

                adj[j * 3 + i] = sign * det2x2(minor);
            }
        }
    }

    return adj;
}

// 計算反矩陣
float* Inverse(float* matrix, int size)
{
    if (matrix == NULL || (size != 2 && size != 3))
        return NULL;

    float det;

    if (size == 2)
        det = det2x2(matrix);
    else
        det = det3x3(matrix);

    // 行列式為零時，不存在反矩陣
    if (det == 0.0f)
        return NULL;

    float* inverse = Adjoint(matrix, size);

    // 檢查伴隨矩陣是否成功建立
    if (inverse == NULL)
        return NULL;

    for (int i = 0; i < size * size; i++)
    {
        inverse[i] /= det;
    }

    return inverse;
}
