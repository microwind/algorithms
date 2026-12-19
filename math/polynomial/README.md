# 秦九韶算法

[数学目录与运行方法](../README.md)

**秦九韶算法**　[JS](./horner.js) · [TS](./Horner.ts) · [C](./horner.c) · [C++](./horner.cpp) · [Go](./horner.go) · [Python](./horner.py) · [Rust](./horner.rs)

从仓库根目录运行 Python 或 JavaScript 示例，其他语言参见上方运行方法。

```sh
python3 math/polynomial/horner.py
node math/polynomial/horner.js
```

给定 P(x) = 2x³ − 3x + 5，如何一次遍历同时得到函数值和斜率？把多项式写成 ((2x + 0)x − 3)x + 5，按降幂输入 `[2, 0, -3, 5]`。缺少的二次项必须补零。

每轮把已有的 Q 更新为 xQ + a。乘积求导得到新导数 Q + xQ′，因此先更新导数，才能用到旧的 Q。

| x = 2 时读入的系数 | 当前值 | 当前导数 |
|---|---:|---:|
| 2 | 2 | 0 |
| 0 | 4 | 2 |
| −3 | 5 | 12 |
| 5 | 15 | 21 |

对 n 个系数做 O(n) 次算术运算，只需 O(1) 个辅助变量。常数多项式的导数为零，空列表没有定义。

**练习** 把两行更新语句调换，手算一次 P(x) = x 在 x = 2 处的结果。这个例子能检测出什么错误？
