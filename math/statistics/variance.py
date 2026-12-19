"""
Copyright © https://github.com/microwind All rights reserved.
@author: jarryli@gmail.com
@version: 1.0

数学算法 - 在线方差 (Welford's Algorithm)

算法步骤：
1. 用当前值与旧均值的差更新均值
2. 累加当前值相对新旧均值的两个差的乘积
3. 总体方差除以 n，样本方差除以 n-1

参数：一组观测值和样本方差标记
返回：均值和方差

时间复杂度：O(n)
空间复杂度：O(1)
"""


def mean_variance(values, sample=False):
    n = 0
    mean = m2 = 0.0
    for x in values:
        n += 1
        delta = x - mean
        mean += delta / n
        # m2 是当前所有数据相对新均值的离差平方和。
        m2 += delta * (x - mean)
    if n == 0 or (sample and n < 2):
        raise ValueError("总体方差至少需要一个值，样本方差至少需要两个值")
    return mean, m2 / (n - 1 if sample else n)


def test_variance():
    """在线方差支持一次性输入和样本修正。"""
    from unittest import TestCase

    check = TestCase()
    check.assertEqual(mean_variance(iter([10, 12, 14, 16])), (13, 5))
    check.assertEqual(mean_variance([1e12-1, 1e12, 1e12+1], True), (1e12, 1))
    check.assertEqual(mean_variance([2]), (2, 0))
    check.assertRaises(ValueError, mean_variance, [])
    check.assertRaises(ValueError, mean_variance, [2], True)


if __name__ == "__main__":
    test_variance()
    print("响应时间的均值与总体方差", mean_variance(iter([10, 12, 14, 16])))
