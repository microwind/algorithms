# 最小二乘拟合直线

[数学目录与运行方法](../README.md)

**最小二乘拟合直线**　[JS](./least_squares.js) · [TS](./LeastSquares.ts) · [C](./least_squares.c) · [C++](./least_squares.cpp) · [Go](./least_squares.go) · [Python](./least_squares.py) · [Rust](./least_squares.rs)

从仓库根目录运行 Python 或 JavaScript 示例，其他语言参见上方运行方法。

```sh
python3 math/statistics/least_squares.py
node math/statistics/least_squares.js
```

给定四个观测点 (0,1)、(1,3)、(2,4)、(3,8)，希望找到直线 y = wx + b，使预测值与观测值的差的平方和最小。

固定斜率 w 时，让残差之和为零可以得到最优截距 b = ȳ − w x̄。代回目标函数，对 w 求导并令导数为零，得到

```text
w = Σ[(xᵢ − x̄)(yᵢ − ȳ)] / Σ[(xᵢ − x̄)²]
b = ȳ − w x̄
```

本例 x̄ = 1.5，ȳ = 4，分子是 11，分母是 5。因此斜率为 2.2，截距约为 0.7。带截距的最小二乘直线经过样本中心点 (1.5,4)。

fit(xs, ys) 需要两组等长、有限且至少含两个观测值的数据。若所有横坐标相同，存在多组斜率和截距给出相同预测，程序拒绝返回唯一斜率。使用普通浮点数，极大尺度的数据建议先缩放。

遍历数据常数次，时间 O(n)，额外空间 O(1)。

**练习** 把最后一个点的纵坐标从 8 换成 80，观察平方损失对离群点的敏感性。用[梯度下降](../optimization/)交叉检查结果。
