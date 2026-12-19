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

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    double x, y;
} Point;
double cross(Point o, Point a, Point b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

int compare(const void *lhs, const void *rhs) {
    const Point *a = lhs, *b = rhs;
    if (a->x != b->x) {
        return a->x < b->x ? -1 : 1;
    }
    return (a->y > b->y) - (a->y < b->y);
}
// 原地排序和去重。调用方提供可容纳 2*n 个点的 hull。
size_t convexHull(Point points[], size_t n, Point hull[]) {
    if (!n) {
        return 0;
    }
    qsort(points, n, sizeof(Point), compare);
    size_t count = 1;
    for (size_t i = 1; i < n; i++) {
        if (compare(&points[i], &points[count - 1]) != 0) {
            points[count++] = points[i];
        }
    }
    if (count == 1) {
        hull[0] = points[0];
        return 1;
    }
    size_t size = 0;
    for (int pass = 0; pass < 2; pass++) {
        size_t start = size;
        for (size_t i = 0; i < count; i++) {
            Point p = points[pass ? count - 1 - i : i];
            while (size >= start + 2 && cross(hull[size - 2], hull[size - 1], p) <= 0) {
                size--;
            }
            hull[size++] = p;
        }
        // 终点将作为下一条链的起点。
        size--;
    }
    return size;
}

// 测试：共线点和重复点
static bool testConvexHull(void) {
    Point p[] = {{1, 1}, {0, 0}, {2, 2}, {1, 1}}, out[8];
    return convexHull(p, 4, out) == 2 && out[0].x == 0 && out[1].x == 2 &&
           convexHull(p, 0, out) == 0;
}

int main(void) {
    if (!testConvexHull()) {
        fprintf(stderr, "共线点和重复点测试失败\n");
        return 1;
    }

    Point points[] = {{0, 0}, {2, 0}, {1, 1}, {2, 2}, {0, 2}, {1, 0}}, hull[12];
    size_t n = convexHull(points, 6, hull);
    for (size_t i = 0; i < n; i++) {
        printf("(%g, %g)\n", hull[i].x, hull[i].y);
    }
    return 0;
}
