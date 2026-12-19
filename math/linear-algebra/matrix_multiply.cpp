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

#include <cstdio>
#include <vector>
using namespace std;

using Matrix = vector<vector<double>>;
Matrix multiply(const Matrix &a, const Matrix &b) {
    if (a.empty() || b.empty() || b.front().empty()) {
        return {};
    }
    size_t m = a.size(), k = b.size(), n = b.front().size();
    for (const auto &row : a) {
        if (row.size() != k) {
            return {};
        }
    }
    for (const auto &row : b) {
        if (row.size() != n) {
            return {};
        }
    }
    Matrix result(m, vector<double>(n));
    // 每次将 B 的一行按 A 的系数加到结果行。
    for (size_t i = 0; i < m; i++) {
        for (size_t t = 0; t < k; t++) {
            for (size_t j = 0; j < n; j++) {
                result[i][j] += a[i][t] * b[t][j];
            }
        }
    }
    return result;
}

// 测试：非方阵相乘
static bool testMatrixMultiply(void) {
    return multiply({{2, 1, 0}, {0, 1, 3}}, {{5, 1}, {8, 2}, {4, 3}}) ==
               Matrix{{18, 4}, {20, 11}} &&
           multiply({{1, 2}}, {{1}}).empty();
}

int main(void) {
    if (!testMatrixMultiply()) {
        fprintf(stderr, "非方阵相乘测试失败\n");
        return 1;
    }

    auto result = multiply({{2, 1, 0}, {0, 1, 3}}, {{5, 1}, {8, 2}, {4, 3}});
    if (result.empty()) {
        return 1;
    }
    for (const auto &row : result) {
        printf("每单的总价与总重：%g %g\n", row[0], row[1]);
    }
    return 0;
}
