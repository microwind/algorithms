# 从矩阵乘法到余弦相似度

[数学目录与运行方法](../README.md) · [高斯消元与回代](./gaussian.md)

**矩阵乘法**　[JS](./matrix_multiply.js) · [TS](./MatrixMultiply.ts) · [C](./matrix_multiply.c) · [C++](./matrix_multiply.cpp) · [Go](./matrix_multiply.go) · [Python](./matrix_multiply.py) · [Rust](./matrix_multiply.rs)

**余弦相似度**　[JS](./cosine.js) · [TS](./Cosine.ts) · [C](./cosine.c) · [C++](./cosine.cpp) · [Go](./cosine.go) · [Python](./cosine.py) · [Rust](./cosine.rs)

从仓库根目录运行 Python 或 JavaScript 示例，其他语言参见上方运行方法。

```sh
python3 math/linear-algebra/matrix_multiply.py
node math/linear-algebra/matrix_multiply.js
python3 math/linear-algebra/cosine.py
node math/linear-algebra/cosine.js
```

## 订单的总价和重量

两笔订单各有三种商品的数量，商品表每行记录单价和重量。用 2×3 的订单矩阵乘 3×2 的商品矩阵，得到每单的两项汇总。

```text
                 [5  1]
[2  1  0]        [8  2]     [18   4]
[0  1  3]    ×   [4  3]  =  [20  11]
```

第一单总价是 2×5 + 1×8 + 0×4 = 18。每个结果都来自左边的一行与右边的一列做点积。输入必须非空、每行等长，且两个矩阵的内部维度相同。m×k 乘 k×n 需要 O(mkn) 次运算，输出占 O(mn) 空间。

## 两个向量方向有多接近？

将向量分别除以自身长度再做点积，得到余弦相似度。示例用查询向量 [1,2,0] 与三个候选向量比较，同向、垂直、反向的结果分别约为 1、0、−1。零向量没有方向，两个向量还必须非空、等长且各分量为有限数。

为了处理 1e200 这样的数，先把各分量除以向量中最大的绝对值，再计算长度。这样保持方向，又避免直接平方溢出。设向量维数为 d，各版时间均为 O(d)。Python、JS 和 TS 保存归一化向量，需要 O(d) 额外空间。C、C++、Go 和 Rust 直接累加点积与模长平方，只用 O(1) 额外空间。

**练习** 给定查询 [1,0] 和候选 [9,9]、[2,0]，分别用原始点积和余弦相似度排序。为什么第一名发生变化？
