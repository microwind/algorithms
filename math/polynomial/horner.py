"""
Copyright © https://github.com/microwind All rights reserved.
@author: jarryli@gmail.com
@version: 1.0

数学算法 - 秦九韶算法 (Horner's Method)

算法步骤：
1. 从最高次系数开始，将当前多项式记为 P
2. 每读入一个系数 a，更新为 xP + a
3. 先用旧值计算 P + xP′，再更新多项式值

参数：降幂排列的系数和求值点 x，缺项补零
返回：多项式值和一阶导数

时间复杂度：O(n)
空间复杂度：O(1)
"""


def horner(coefficients, x):
    if not coefficients:
        raise ValueError("至少需要一个系数")
    value, derivative = coefficients[0], 0
    for i in range(1, len(coefficients)):
        # 新多项式为 x * P(x) + a，求导时要用更新前的 P(x)。
        derivative = derivative * x + value
        value = value * x + coefficients[i]
    return value, derivative


def test_horner():
    """秦九韶算法与直接求值一致。"""
    from unittest import TestCase

    check = TestCase()
    check.assertEqual(horner([7], 2), (7, 0))
    for x in range(-4, 5):
        check.assertEqual(horner([2, 0, -3, 5], x), (2*x**3 - 3*x + 5, 6*x*x - 3))
    check.assertRaises(ValueError, horner, [], 1)


if __name__ == "__main__":
    test_horner()
    print("2x³ - 3x + 5 在 x=2 处的值和导数：", horner([2, 0, -3, 5], 2))
