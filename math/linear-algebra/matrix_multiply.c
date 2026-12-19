/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 矩阵乘法 (Matrix Multiplication)
 *
 * 算法步骤：
 * 1. 检查两个矩阵的公共维度 k
 * 2. 固定 A 的第 i 行和 B 的第 j 列
 * 3. 累加 k 个对应元素的乘积，得到结果的第 i 行第 j 列
 *
 * 参数：m×k 矩阵 A 和 k×n 矩阵 B
 * 返回：m×n 的乘积矩阵
 *
 * 时间复杂度：O(mkn)
 * 空间复杂度：O(mn)
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

// 按行存储，调用方为 result 分配 m*n 个元素，不能与输入共用空间。
bool multiply(const double a[], size_t m, size_t k, const double b[], size_t rows, size_t n,
              double result[]) {
    if (!m || !k || !n || k != rows) {
        return false;
    }
    for (size_t i = 0; i < m; i++) {
        for (size_t j = 0; j < n; j++) {
            double dot = 0;
            for (size_t t = 0; t < k; t++) {
                dot += a[i * k + t] * b[t * n + j];
            }
            result[i * n + j] = dot;
        }
    }
    return true;
}

// 测试：非方阵相乘
static bool testMatrixMultiply(void) {
    double a[] = {2, 1, 0, 0, 1, 3}, b[] = {5, 1, 8, 2, 4, 3}, out[4];
    return multiply(a, 2, 3, b, 3, 2, out) && out[0] == 18 && out[1] == 4 && out[2] == 20 &&
           out[3] == 11 && !multiply(a, 2, 3, b, 2, 2, out);
}

int main(void) {
    if (!testMatrixMultiply()) {
        fprintf(stderr, "非方阵相乘测试失败\n");
        return 1;
    }

    double a[] = {2, 1, 0, 0, 1, 3}, b[] = {5, 1, 8, 2, 4, 3}, result[4];
    if (!multiply(a, 2, 3, b, 3, 2, result)) {
        return 1;
    }
    for (size_t i = 0; i < 2; i++) {
        printf("每单的总价与总重：%g %g\n", result[2 * i], result[2 * i + 1]);
    }
    return 0;
}
