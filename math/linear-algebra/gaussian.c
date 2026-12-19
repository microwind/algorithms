/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 高斯消元 (Gaussian Elimination)
 *
 * 算法步骤：
 * 1. 将增广矩阵每行除以该行系数的最大绝对值
 * 2. 逐列选择绝对值最大的可用主元，交换行并消去下方元素
 * 3. 从最后一行开始回代，依次求出各未知量
 *
 * 参数：n 阶方阵 A 和向量 b
 * 返回：方程组 Ax = b 的解，主元过小时报告失败
 *
 * 时间复杂度：O(n³)
 * 空间复杂度：增广矩阵 O(n²)，原地消元额外空间 O(1)
 */

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

// 传入系数矩阵的副本作为工作区，消元会修改 a。x 至少有 n 个位置。
// 调用前确保 n > 0，右端项会写入增广矩阵最后一列。
bool solve(size_t n, double a[n][n + 1], const double b[], double x[]) {
    for (size_t i = 0; i < n; i++) {
        double scale = 0;
        for (size_t j = 0; j < n; j++) {
            if (!isfinite(a[i][j])) {
                return false;
            }
            scale = fmax(scale, fabs(a[i][j]));
        }
        if (!scale || !isfinite(b[i])) {
            return false;
        }
        a[i][n] = b[i];
        for (size_t j = 0; j <= n; j++) {
            a[i][j] /= scale;
        }
    }
    for (size_t k = 0; k < n; k++) {
        // 当前列剩余行中绝对值最大的元素作为主元。
        size_t pivot = k;
        for (size_t i = k + 1; i < n; i++) {
            if (fabs(a[i][k]) > fabs(a[pivot][k])) {
                pivot = i;
            }
        }
        for (size_t j = k; j <= n; j++) {
            double temp = a[k][j];
            a[k][j] = a[pivot][j];
            a[pivot][j] = temp;
        }
        if (fabs(a[k][k]) <= 1e-12) {
            return false;
        }
        for (size_t i = k + 1; i < n; i++) {
            double factor = a[i][k] / a[k][k];
            for (size_t j = k; j <= n; j++) {
                a[i][j] -= factor * a[k][j];
            }
        }
    }
    for (size_t i = n; i-- > 0;) {
        double rhs = a[i][n];
        for (size_t j = i + 1; j < n; j++) {
            rhs -= a[i][j] * x[j];
        }
        x[i] = rhs / a[i][i];
        if (!isfinite(x[i])) {
            return false;
        }
    }
    return true;
}

// 测试：交换主元行和奇异矩阵
static bool testGaussian(void) {
    double a[2][3] = {{0, 2, 0}, {1, 1, 0}}, b[] = {8, 7}, singular[2][3] = {{1, 2, 0}, {2, 4, 0}},
           x[2];
    return solve(2, a, b, x) && x[0] == 3 && x[1] == 4 && !solve(2, singular, b, x);
}

int main(void) {
    if (!testGaussian()) {
        fprintf(stderr, "交换主元行和奇异矩阵测试失败\n");
        return 1;
    }

    double a[2][3] = {{0, 2, 0}, {1, 1, 0}}, b[] = {8, 7}, x[2];
    if (!solve(2, a, b, x)) {
        return 1;
    }
    printf("方程组的解：%g %g\n", x[0], x[1]);
    return 0;
}
