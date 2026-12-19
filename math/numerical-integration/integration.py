"""
Copyright © https://github.com/microwind All rights reserved.
@author: jarryli@gmail.com
@version: 1.0

数学算法 - 数值积分 (Trapezoidal and Simpson's Rules)

算法步骤：
1. 将区间等分为 n 段，步长 h = (b-a)/n
2. 梯形法将端点权重减半，累加后乘 h
3. 辛普森法每两段拟合抛物线，权重为 1,4,2,…,4,1，最后乘 h/3

参数：函数 f、积分上下限 a 和 b、正整数分段数 n
返回：定积分近似值

时间复杂度：O(n)
空间复杂度：O(1)
"""

from math import fsum, pi, sin


def _step(a, b, n):
    if type(n) is not int or n <= 0:
        raise ValueError("分段数必须为正整数")
    return (b - a) / n


def trapezoid(f, a, b, n):
    h = _step(a, b, n)
    # 内部点被相邻两个梯形共用，两个端点各占一半。
    interior = fsum(f(a + i * h) for i in range(1, n))
    return h * (f(a) / 2 + interior + f(b) / 2)


def simpson(f, a, b, n):
    h = _step(a, b, n)
    if n % 2:
        raise ValueError("辛普森法要求偶数段")
    # 每两段共用一条抛物线，合并后权重为 1,4,2,4,...,1。
    interior = fsum((4 if i % 2 else 2) * f(a + i * h) for i in range(1, n))
    return h / 3 * (f(a) + interior + f(b))


def test_integration():
    """反向积分、已知积分与非法分段。"""
    import math
    from unittest import TestCase

    check = TestCase()
    for integrate in (trapezoid, simpson):
        check.assertAlmostEqual(integrate(lambda x: 2*x, 3, 1, 4), -8)
        check.assertAlmostEqual(integrate(math.sin, 0, math.pi, 1024), 2, places=5)
        for n in (0, -2, 2.5):
            check.assertRaises(ValueError, integrate, math.sin, 0, 1, n)
    check.assertAlmostEqual(simpson(lambda x: x**3, 0, 1, 2), 0.25)
    check.assertRaises(ValueError, simpson, math.sin, 0, 1, 3)


if __name__ == "__main__":
    test_integration()
    print("分段数、梯形误差、辛普森误差")
    for n in (4, 8, 16, 32):
        print(n, abs(trapezoid(sin, 0, pi, n) - 2), abs(simpson(sin, 0, pi, n) - 2))
