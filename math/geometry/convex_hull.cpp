/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 二维凸包 (Andrew's Monotone Chain)
 *
 * 算法步骤：
 * 1. 按横坐标、纵坐标依次排序并去重
 * 2. 正向和反向各扫描一次，遇到非左转就弹出中间点
 * 3. 去掉两条链重合的端点，再拼接
 *
 * 参数：平面上的 n 个点
 * 返回：逆时针顶点序列，首点不重复，全共线时仅保留端点
 *
 * 时间复杂度：O(n log n)
 * 空间复杂度：O(n)
 */

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <vector>
using namespace std;

typedef struct {
    double x, y;
} Point;
double cross(Point o, Point a, Point b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

vector<Point> convexHull(vector<Point> points) {
    sort(points.begin(), points.end(),
         [](Point a, Point b) { return a.x == b.x ? a.y < b.y : a.x < b.x; });
    points.erase(unique(points.begin(), points.end(),
                        [](Point a, Point b) { return a.x == b.x && a.y == b.y; }),
                 points.end());
    if (points.size() < 2) {
        return points;
    }
    vector<Point> hull;
    for (int pass = 0; pass < 2; pass++) {
        size_t start = hull.size();
        for (Point p : points) {
            // 只弹出本轮扫描的点，避免破坏已完成的另一条链。
            while (hull.size() >= start + 2 && cross(hull[hull.size() - 2], hull.back(), p) <= 0) {
                hull.pop_back();
            }
            hull.push_back(p);
        }
        hull.pop_back();
        reverse(points.begin(), points.end());
    }
    return hull;
}

// 测试：共线点和重复点
static bool testConvexHull(void) {
    auto hull = convexHull({{1, 1}, {0, 0}, {2, 2}, {1, 1}});
    return hull.size() == 2 && hull[0].x == 0 && hull[1].x == 2 && convexHull({}).empty();
}

int main(void) {
    if (!testConvexHull()) {
        fprintf(stderr, "共线点和重复点测试失败\n");
        return 1;
    }

    auto hull = convexHull({{0, 0}, {2, 0}, {1, 1}, {2, 2}, {0, 2}, {1, 0}});
    for (Point p : hull) {
        printf("(%g, %g)\n", p.x, p.y);
    }
    return 0;
}
