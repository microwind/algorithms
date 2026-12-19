# 复合梯形法与辛普森法

[数学目录与运行方法](../README.md)

**复合梯形法与辛普森法**　[JS](./integration.js) · [TS](./Integration.ts) · [C](./integration.c) · [C++](./integration.cpp) · [Go](./integration.go) · [Python](./integration.py) · [Rust](./integration.rs)

从仓库根目录运行 Python 或 JavaScript 示例，其他语言参见上方运行方法。

```sh
python3 math/numerical-integration/integration.py
node math/numerical-integration/integration.js
```

把 [0, π] 分成 n 段，步长 h = π/n。用 sin(x) 的定积分 2 作为参照，比较相同采样预算下的绝对误差。

- 梯形法用直线连接相邻采样点。内部点权重为 1，两端各为 1/2，最后乘 h。
- 辛普森法每两段拟合一条抛物线。权重依次为 1、4、2、4、…、1，最后乘 h/3。因此 n 必须为正偶数。

| 分段数 | 梯形法误差 | 辛普森法误差 |
|---:|---:|---:|
| 4 | 0.103881 | 0.004560 |
| 8 | 0.025768 | 0.000269 |
| 16 | 0.006430 | 0.00001659 |
| 32 | 0.001607 | 0.00000103 |

两者各调用函数 n+1 次，逐项累加，无需存下全部采样点。对足够光滑的函数，固定区间上两种方法的截断误差分别为 O(h²) 和 O(h⁴)。步长减半，表中误差分别约缩小到 1/4 和 1/16。函数不光滑或舍入误差占主导时，不能照搬此规律。

**练习** 换成 [0,1] 上的 x³，先预测 n=2 时哪种方法能得到 0.25，再将上下限交换。
