"""
Copyright © https://github.com/microwind All rights reserved.
@author: jarryli@gmail.com
@version: 1.0

数学算法 - 牛顿迭代法 (Newton's Method)

算法步骤：
1. 先检查残差，初值已是根时无需计算导数
2. 用切线与横轴的交点 x - f(x)/f′(x) 更新 x
3. 斜率为零或超过更新上限时报告失败，k 为实际迭代次数

参数：函数 f、导函数、初值、残差容差和更新上限
返回：近似根和实际更新次数

时间复杂度：O(k)
空间复杂度：O(1)
"""

from math import isfinite


def newton(f, derivative, x, tol=1e-10, limit=50):
    if not isfinite(tol) or tol <= 0 or type(limit) is not int or limit < 0:
        raise ValueError("容差须为有限正数，迭代上限须为非负整数")
    for step in range(limit + 1):
        if not isfinite(x):
            raise ArithmeticError("迭代点非有限")
        y = f(x)
        if not isfinite(y):
            raise ArithmeticError("函数值非有限")
        # 先验根，避免在重根处计算 0/0。
        if abs(y) <= tol:
            return x, step
        if step == limit:
            break
        slope = derivative(x)
        if not isfinite(slope) or slope == 0:
            raise ArithmeticError("切线斜率不可用")
        x -= y / slope
    raise ArithmeticError("迭代次数耗尽，残差仍超过容差")


def test_newton():
    """牛顿法处理重根、水平切线与周期振荡。"""
    import math
    from unittest import TestCase

    check = TestCase()
    root, steps = newton(lambda x: x*x-2, lambda x: 2*x, 1)
    check.assertAlmostEqual(root, math.sqrt(2))
    check.assertEqual(steps, 4)
    check.assertEqual(newton(lambda x: x*x, lambda x: 2*x, 0), (0, 0))
    check.assertRaises(ArithmeticError, newton, lambda x: x*x-2, lambda x: 2*x, 0)
    check.assertRaises(ArithmeticError, newton, lambda x: x**3-2*x+2, lambda x: 3*x*x-2, 0)
    check.assertRaises(ValueError, newton, abs, abs, 1, 0)


if __name__ == "__main__":
    test_newton()
    print("√2 和更新次数：", newton(lambda x: x*x - 2, lambda x: 2*x, 1.0))
