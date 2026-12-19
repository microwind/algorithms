# 梯度下降拟合直线

[数学目录与运行方法](../README.md)

**梯度下降拟合直线**　[JS](./gradient_descent.js) · [TS](./GradientDescent.ts) · [C](./gradient_descent.c) · [C++](./gradient_descent.cpp) · [Go](./gradient_descent.go) · [Python](./gradient_descent.py) · [Rust](./gradient_descent.rs)

从仓库根目录运行 Python 或 JavaScript 示例，其他语言参见上方运行方法。

```sh
python3 math/optimization/gradient_descent.py
node math/optimization/gradient_descent.js
```

和[最小二乘法](../statistics/least_squares.md)使用相同的四个观测点。这次从 w = b = 0 开始，每轮根据全体观测的误差调整两个参数。

```text
eᵢ = wxᵢ + b − yᵢ
损失 L = Σeᵢ² / (2n)
∂L/∂w = Σ(eᵢxᵢ) / n
∂L/∂b = Σeᵢ / n
```

每个参数都减去学习率乘以对应梯度。两项梯度必须来自同一次预测。第一轮梯度为 (−8.75, −4)，学习率 0.1 时，更新得到 (0.875, 0.4)。

默认在梯度的欧氏长度不超过 10⁻⁸ 时停止。示例经过 530 次更新，斜率约为 2.199999986，截距约为 0.700000030，与公式解的差均小于 10⁻⁶。这个停止条件衡量梯度大小，允许拟合后仍有残差。

输入需至少两对有限观测且横坐标有变化。固定学习率取决于输入尺度，过大会振荡或发散。遇到非有限梯度或达到上限仍未收敛时程序报错。每轮扫描 n 条数据，k 轮耗时 O(nk)，额外空间 O(1)。

**练习** 分别尝试学习率 0.01、0.1 和 1。记录更新次数或失败原因，再把横坐标放大十倍，解释为什么原来的学习率可能不再适用。
