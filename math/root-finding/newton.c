/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 牛顿迭代法 (Newton's Method)
 *
 * 算法步骤：
 * 1. 先检查残差，初值已是根时无需计算导数
 * 2. 用切线与横轴的交点 x - f(x)/f′(x) 更新 x
 * 3. 斜率为零或超过更新上限时报告失败，k 为实际迭代次数
 *
 * 参数：函数 f、导函数、初值、残差容差和更新上限
 * 返回：近似根和实际更新次数
 *
 * 时间复杂度：O(k)
 * 空间复杂度：O(1)
 */

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

typedef double (*Function)(double);
bool newton(Function f, Function derivative, double x, double tol, int limit, double *root,
            int *steps) {
    if (!isfinite(tol) || tol <= 0 || limit < 0) {
        return false;
    }
    for (int i = 0;; i++) {
        if (!isfinite(x)) {
            return false;
        }
        double y = f(x);
        if (!isfinite(y)) {
            return false;
        }
        // 重根处导数可能为零，先判断残差。
        if (fabs(y) <= tol) {
            *root = x;
            *steps = i;
            return true;
        }
        if (i == limit) {
            return false;
        }
        double slope = derivative(x);
        if (!isfinite(slope) || slope == 0) {
            return false;
        }
        x -= y / slope;
    }
}

double squareMinusTwo(double x) { return x * x - 2; }

double derivative(double x) { return 2 * x; }

// 测试：求平方根和零斜率
static bool testNewton(void) {
    double root;
    int steps;
    return newton(squareMinusTwo, derivative, 1, 1e-10, 50, &root, &steps) &&
           fabs(root * root - 2) < 1e-10 && steps == 4 &&
           !newton(squareMinusTwo, derivative, 0, 1e-10, 50, &root, &steps);
}

int main(void) {
    if (!testNewton()) {
        fprintf(stderr, "求平方根和零斜率测试失败\n");
        return 1;
    }

    double root;
    int steps;
    if (!newton(squareMinusTwo, derivative, 1, 1e-10, 50, &root, &steps)) {
        return 1;
    }
    printf("近似根和更新次数：%.12f %d\n", root, steps);
    return 0;
}
