"""
Copyright © https://github.com/microwind All rights reserved.
@author: jarryli@gmail.com
@version: 1.0

数学算法 - 蒙特卡洛估算圆周率 (Monte Carlo)

算法步骤：
1. 每次从伪随机序列中取两个数作为单位正方形内的坐标
2. 统计 x² + y² ≤ 1 的命中比例 p
3. 四分之一圆的面积为 π/4，用 4p 估算 π

参数：采样次数 n 和随机种子
返回：π 的估计值与估计标准误

时间复杂度：O(n)
空间复杂度：O(1)
"""

from math import sqrt


def estimate_pi(n, seed=42):
    if type(n) is not int or not 0 < n <= 2**53 - 1:
        raise ValueError("采样次数必须为正的安全整数")
    if type(seed) is not int or not 0 < seed < 2147483647:
        raise ValueError("种子应在 1 到 2147483646 之间")

    # 各语言使用相同的 Park–Miller 序列，便于逐点复现。
    def uniform():
        nonlocal seed
        seed = seed * 16807 % 2147483647
        return seed / 2147483647

    hits = 0
    for _ in range(n):
        x, y = uniform(), uniform()
        if x*x + y*y <= 1:
            hits += 1
    p = hits / n
    return 4*p, 4*sqrt(p*(1-p) / n)


def test_monte_carlo():
    """蒙特卡洛固定种子与标准误。"""
    from unittest import TestCase

    check = TestCase()
    value, error = estimate_pi(1000, 42)
    check.assertEqual(value, 3.136)
    check.assertAlmostEqual(error, 0.05205289617)
    check.assertEqual(estimate_pi(1000), (value, error))
    check.assertNotEqual(estimate_pi(1000, 7), (value, error))
    check.assertRaises(ValueError, estimate_pi, 0)
    check.assertRaises(ValueError, estimate_pi, 100, 0)


if __name__ == "__main__":
    test_monte_carlo()
    print("采样数、π 估计值和估计标准误")
    for count in (1000, 10000, 100000):
        print(count, *estimate_pi(count))
