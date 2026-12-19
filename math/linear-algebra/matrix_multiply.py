"""
Copyright © https://github.com/microwind All rights reserved.
@author: jarryli@gmail.com
@version: 1.0

数学算法 - 矩阵乘法 (Matrix Multiplication)

算法步骤：
1. 检查两个矩阵的公共维度 k
2. 固定 A 的第 i 行和 B 的第 j 列
3. 累加 k 个对应元素的乘积，得到结果的第 i 行第 j 列

参数：m×k 矩阵 A 和 k×n 矩阵 B
返回：m×n 的乘积矩阵

时间复杂度：O(mkn)
空间复杂度：O(mn)
"""


def _shape(matrix):
    if not matrix or not matrix[0] or any(len(r) != len(matrix[0]) for r in matrix):
        raise ValueError("矩阵必须非空且各行等长")
    return len(matrix), len(matrix[0])


def multiply(a, b):
    m, k = _shape(a)
    rows, n = _shape(b)
    if k != rows:
        raise ValueError("左矩阵列数必须等于右矩阵行数")
    # 每个输出元素是 A 的一行与 B 的一列的点积。
    return [[sum(a[i][t] * b[t][j] for t in range(k))
             for j in range(n)] for i in range(m)]


def test_matrix():
    """矩阵乘法与形状检查。"""
    from unittest import TestCase

    check = TestCase()
    check.assertEqual(multiply([[2, 1, 0], [0, 1, 3]], [[5, 1], [8, 2], [4, 3]]),
                     [[18, 4], [20, 11]])
    for a in ([], [[]], [[1, 2]], [[1], [2, 3]]):
        check.assertRaises(ValueError, multiply, a, [[1]])


if __name__ == "__main__":
    test_matrix()
    # 两笔订单、三种商品，右侧两列分别为单价与单件重量。
    print("每单的总价与总重", multiply([[2, 1, 0], [0, 1, 3]], [[5, 1], [8, 2], [4, 3]]))
