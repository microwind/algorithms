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
 * 空间复杂度：O(n²)
 */

#include <cmath>
#include <cstdio>
#include <utility>
#include <vector>
using namespace std;

bool solve(vector<vector<double>> a, const vector<double> &b, vector<double> &x) {
    size_t n = a.size();
    if (!n || b.size() != n) {
        return false;
    }
    for (const auto &row : a) {
        if (row.size() != n) {
            return false;
        }
    }
    x.resize(n);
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
        a[i].push_back(b[i]);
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
        swap(a[k], a[pivot]);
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
    vector<double> x;
    return solve({{0, 2}, {1, 1}}, {8, 7}, x) && x == vector<double>{3, 4} &&
           !solve({{1, 2}, {2, 4}}, {3, 6}, x);
}

int main(void) {
    if (!testGaussian()) {
        fprintf(stderr, "交换主元行和奇异矩阵测试失败\n");
        return 1;
    }

    vector<double> x;
    if (!solve({{0, 2}, {1, 1}}, {8, 7}, x)) {
        return 1;
    }
    printf("方程组的解：%g %g\n", x[0], x[1]);
    return 0;
}
