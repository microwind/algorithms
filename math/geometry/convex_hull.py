"""
Copyright © https://github.com/microwind All rights reserved.
@author: jarryli@gmail.com
@version: 1.0

数学算法 - 二维凸包 (Andrew's Monotone Chain)

算法步骤：
1. 按横坐标、纵坐标依次排序并去重
2. 正向和反向各扫描一次，遇到非左转就弹出中间点
3. 去掉两条链重合的端点，再拼接

参数：平面上的 n 个点
返回：逆时针顶点序列，首点不重复，全共线时仅保留端点

时间复杂度：O(n log n)
空间复杂度：O(n)
"""


def cross(o, a, b):
    return (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0])


def _chain(points):
    chain = []
    for p in points:
        # 仅保留左转，去掉右转点和共线的中间点。
        while len(chain) >= 2 and cross(chain[-2], chain[-1], p) <= 0:
            chain.pop()
        chain.append(p)
    return chain


def convex_hull(points):
    ordered = sorted(set((x, y) for x, y in points))
    if len(ordered) < 2:
        return ordered
    lower = _chain(ordered)
    upper = _chain(reversed(ordered))
    return lower[:-1] + upper[:-1]  # 两条链共享端点


def test_hull():
    """凸包保留逆时针顶点，排除重复点和边上中间点。"""
    from unittest import TestCase

    check = TestCase()
    corners = [(0, 0), (2, 0), (2, 2), (0, 2)]
    check.assertEqual(convex_hull([(1, 1), (2, 2), (1, 0)] + corners), corners)
    check.assertEqual(convex_hull([]), [])
    check.assertEqual(convex_hull([[1, 1]] * 2), [(1, 1)])
    check.assertEqual(convex_hull([(1, 1), (2, 2), (0, 0)]), [(0, 0), (2, 2)])


if __name__ == "__main__":
    test_hull()
    print("围栏拐点", convex_hull([(0, 0), (2, 0), (1, 1), (2, 2), (0, 2), (1, 0)]))
