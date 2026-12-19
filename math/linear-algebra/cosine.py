"""
Copyright © https://github.com/microwind All rights reserved.
@author: jarryli@gmail.com
@version: 1.0

数学算法 - 余弦相似度 (Cosine Similarity)

算法步骤：
1. 分别找到两个向量的最大分量绝对值
2. 先缩放再计算模长，避免大数直接平方溢出
3. 计算单位向量的点积，零向量没有方向

参数：两个长度为 n 的非零实向量
返回：夹角余弦，同向约为 1，反向约为 -1

时间复杂度：O(n)
空间复杂度：O(n)
"""

from math import fsum, isfinite, sqrt


def _normalize(vector):
    if not all(isfinite(x) for x in vector):
        raise ValueError("向量分量必须有限")
    scale = max(map(abs, vector))
    if scale == 0:
        raise ValueError("零向量没有方向")
    # 先缩放再平方，避免大分量平方时溢出。
    scaled = [x / scale for x in vector]
    length = sqrt(fsum(x * x for x in scaled))
    return [x / length for x in scaled]


def cosine(a, b):
    if not a or len(a) != len(b):
        raise ValueError("向量必须非空且等长")
    return fsum(x * y for x, y in zip(_normalize(a), _normalize(b)))


def test_cosine():
    """余弦相似度与极大分量。"""
    import math
    from unittest import TestCase

    check = TestCase()
    for b, expected in [([1, 2], 1), ([2, -1], 0), ([-1, -2], -1)]:
        check.assertAlmostEqual(cosine([1e200, 2e200], b), expected)
    for a in ([], [1], [0, 0], [math.inf, 1]):
        check.assertRaises(ValueError, cosine, a, [1, 2])


if __name__ == "__main__":
    test_cosine()
    query = [1, 2, 0]
    for item in [[2, 4, 0], [0, 0, 1], [-1, -2, 0]]:
        print(item, "余弦相似度：", round(cosine(query, item), 6))
