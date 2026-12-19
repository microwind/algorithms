"""
Copyright © https://github.com/microwind All rights reserved.
@author: jarryli@gmail.com
@version: 1.0

数学算法 - 一元线性回归 (Least Squares)

算法步骤：
1. 分别计算 x 和 y 的均值
2. 将中心化后的乘积和除以 x 的离差平方和，得到 w
3. 由直线通过样本中心点求出 b，横坐标全相同时斜率不唯一

参数：n 对观测值 x 和 y
返回：拟合直线 y = wx + b 的斜率和截距

时间复杂度：O(n)
空间复杂度：O(1)
"""

from math import fsum, isfinite


def fit(xs, ys):
    n = len(xs)
    if n < 2 or n != len(ys) or not all(map(isfinite, xs)) or not all(map(isfinite, ys)):
        raise ValueError("至少需要两对有限观测值")
    if min(xs) == max(xs):
        raise ValueError("横坐标相同时无法确定唯一斜率")
    mx, my = fsum(xs) / n, fsum(ys) / n
    # 先中心化，减少两个大数相减造成的精度损失。
    xx = fsum((x - mx)**2 for x in xs)
    if xx == 0:
        raise ValueError("横坐标没有足够变化，无法确定斜率")
    xy = fsum((x - mx) * (y - my) for x, y in zip(xs, ys))
    slope = xy / xx
    return slope, my - slope * mx


def test_least_squares():
    """最小二乘拟合与退化数据。"""
    from unittest import TestCase

    check = TestCase()
    w, b = fit([0, 1, 2, 3], [1, 3, 4, 8])
    check.assertAlmostEqual(w, 2.2)
    check.assertAlmostEqual(b, 0.7)
    check.assertEqual(fit([0, 2], [4, 0]), (-2, 4))
    check.assertRaises(ValueError, fit, [0.1]*3, [1, 2, 3])
    check.assertRaises(ValueError, fit, [0, 1], [0])


if __name__ == "__main__":
    test_least_squares()
    print("斜率和截距", fit([0, 1, 2, 3], [1, 3, 4, 8]))
