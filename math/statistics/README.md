# 用 Welford 算法在线计算方差

[数学目录与运行方法](../README.md) · [最小二乘拟合直线](./least_squares.md)

**用 Welford 算法在线计算方差**　[JS](./variance.js) · [TS](./Variance.ts) · [C](./variance.c) · [C++](./variance.cpp) · [Go](./variance.go) · [Python](./variance.py) · [Rust](./variance.rs)

从仓库根目录运行 Python 或 JavaScript 示例，其他语言参见上方运行方法。

```sh
python3 math/statistics/variance.py
node math/statistics/variance.js
```

监控服务不断收到请求耗时。如何只读一遍数据就算出平均值和波动大小？

保存计数 n、均值 mean 和离差平方和 M2。读到 x 时先增加 n，再依次更新：

```text
delta = x - mean
mean  = mean + delta / n
M2    = M2 + delta × (x - mean)
```

delta 用旧均值，最后一行用新均值。以 10 和 12 为例，第二次更新时均值从 10 变成 11，M2 增加 2×1 = 2，恰好等于 (10−11)² + (12−11)²。

示例输入 10、12、14、16 毫秒，返回均值 13 毫秒和总体方差 5 平方毫秒。第二个参数设为真时用 n−1 作分母，返回样本方差 20/3。总体方差至少需要一个观测，样本方差至少需要两个。

时间 O(n)，额外空间 O(1)。与直接计算“平方的均值减去均值的平方”相比，这种方法能减轻两个大而接近的数相减导致的精度损失。

**练习** 把每个耗时加上 10¹²，比较两种公式。理论上平移不改变方差，实际计算呢？
