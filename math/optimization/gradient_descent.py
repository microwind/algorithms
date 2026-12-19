"""
Copyright © https://github.com/microwind All rights reserved.
@author: jarryli@gmail.com
@version: 1.0

数学算法 - 梯度下降 (Gradient Descent)

算法步骤：
1. 从 w = b = 0 开始，计算每个预测误差 e = wx + b - y
2. 对 ex 和 e 分别取均值，得到两个偏导数
3. 沿负梯度更新，梯度足够小时停止，k 为迭代次数

参数：n 对观测值、学习率、梯度容差和更新上限
返回：斜率、截距和实际更新次数

时间复杂度：O(nk)
空间复杂度：O(1)
"""

from math import hypot, isfinite


def gradient_descent(xs, ys, rate=0.1, tol=1e-8, limit=5000):
    n = len(xs)
    if n < 2 or n != len(ys) or not all(map(isfinite, xs)) or not all(map(isfinite, ys)):
        raise ValueError("至少需要两对有限观测值")
    if min(xs) == max(xs):
        raise ValueError("横坐标相同时无法确定唯一斜率")
    if not (isfinite(rate) and rate > 0 and isfinite(tol) and tol > 0):
        raise ValueError("学习率和容差须为有限正数")
    if type(limit) is not int or limit < 0:
        raise ValueError("迭代上限须为非负整数")

    w = b = 0.0
    for step in range(limit + 1):
        dw = db = 0.0
        for x, y in zip(xs, ys):
            error = w*x + b - y
            dw += error * x
            db += error
        # 损失为均方误差的一半，两个梯度均基于同一组旧参数。
        dw, db = dw / n, db / n
        norm = hypot(dw, db)
        if not isfinite(norm):
            raise ArithmeticError("梯度非有限，请减小学习率或缩放输入")
        if norm <= tol:
            return w, b, step
        if step == limit:
            break
        w -= rate * dw
        b -= rate * db
    raise ArithmeticError("迭代次数耗尽，梯度仍超过容差")


def test_gradient_descent():
    """梯度下降与解析解一致，拒绝无效学习率并报告不收敛。"""
    from unittest import TestCase

    check = TestCase()
    xs, ys = [0, 1, 2, 3], [1, 3, 4, 8]
    w, b, steps = gradient_descent(xs, ys)
    check.assertGreater(steps, 0)
    # 同一组数据的最小二乘解析解为 w = 2.2，b = 0.7。
    for actual, expected in zip((w, b), (2.2, 0.7)):
        check.assertAlmostEqual(actual, expected, delta=1e-6)
    check.assertRaises(ValueError, gradient_descent, xs, ys, 0)
    check.assertRaises(ArithmeticError, gradient_descent, xs, ys, limit=1)
    check.assertRaises(ArithmeticError, gradient_descent, xs, ys, rate=10)


if __name__ == "__main__":
    test_gradient_descent()
    print("斜率、截距和更新次数", gradient_descent([0, 1, 2, 3], [1, 3, 4, 8]))
