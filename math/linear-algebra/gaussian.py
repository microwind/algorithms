"""
Copyright © https://github.com/microwind All rights reserved.
@author: jarryli@gmail.com
@version: 1.0

数学算法 - 高斯消元 (Gaussian Elimination)

算法步骤：
1. 将增广矩阵每行除以该行系数的最大绝对值
2. 逐列选择绝对值最大的可用主元，交换行并消去下方元素
3. 从最后一行开始回代，依次求出各未知量

参数：n 阶方阵 A 和向量 b
返回：方程组 Ax = b 的解，主元过小时报告失败

时间复杂度：O(n³)
空间复杂度：O(n²)
"""

from math import isfinite


def solve(a, b):
    n = len(a)
    if not n or len(b) != n or any(len(row) != n for row in a):
        raise ValueError("需要非空方阵和等长的右端向量")
    # 复制成增广矩阵，同时对每行做尺度归一化。
    rows = []
    for row, rhs in zip(a, b):
        if not all(map(isfinite, row)) or not isfinite(rhs):
            raise ValueError("输入必须有限")
        scale = max(map(abs, row))
        if not scale:
            raise ValueError("存在全零系数行，无法确定唯一解")
        rows.append([v / scale for v in row] + [rhs / scale])

    for k in range(n):
        pivot = max(range(k, n), key=lambda i: abs(rows[i][k]))
        rows[k], rows[pivot] = rows[pivot], rows[k]
        if abs(rows[k][k]) <= 1e-12:
            raise ValueError("主元过小，无法可靠确定唯一解")
        for i in range(k + 1, n):
            factor = rows[i][k] / rows[k][k]
            for j in range(k, n + 1):
                rows[i][j] -= factor * rows[k][j]

    # 从最后一个方程开始回代，右侧的未知量已经求出。
    x = [0.0] * n
    for i in reversed(range(n)):
        known = sum(rows[i][j] * x[j] for j in range(i + 1, n))
        x[i] = (rows[i][n] - known) / rows[i][i]
        if not isfinite(x[i]):
            raise ArithmeticError("计算超出浮点范围")
    return x


def test_gaussian():
    """高斯消元换行、回代与奇异矩阵。"""
    from unittest import TestCase

    check = TestCase()
    a = [[0, 2], [1, 1]]
    check.assertEqual(solve(a, [8, 7]), [3, 4])
    check.assertEqual(a, [[0, 2], [1, 1]])
    check.assertEqual(solve([[1e-20]], [2e-20]), [2])
    matrix = [[2, 1, -1], [-3, -1, 2], [-2, 1, 2]]
    rhs = [8, -11, -3]
    x = solve(matrix, rhs)
    for row, target in zip(matrix, rhs):
        check.assertAlmostEqual(sum(a*b for a, b in zip(row, x)), target)
    check.assertRaises(ValueError, solve, [[1, 2], [2, 4]], [3, 6])
    check.assertRaises(ValueError, solve, [[1, 2]], [1])


if __name__ == "__main__":
    test_gaussian()
    print("2y = 8, x + y = 7：", solve([[0, 2], [1, 1]], [8, 7]))
