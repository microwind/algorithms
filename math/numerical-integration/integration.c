/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 数值积分 (Trapezoidal and Simpson's Rules)
 *
 * 算法步骤：
 * 1. 将区间等分为 n 段，步长 h = (b-a)/n
 * 2. 梯形法将端点权重减半，累加后乘 h
 * 3. 辛普森法每两段拟合抛物线，权重为 1,4,2,…,4,1，最后乘 h/3
 *
 * 参数：函数 f、积分上下限 a 和 b、正整数分段数 n
 * 返回：定积分近似值
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

typedef double (*Function)(double);
double trapezoid(Function f, double a, double b, int n) {
    if (n <= 0) {
        return NAN;
    }
    double h = (b - a) / n, sum = (f(a) + f(b)) / 2;
    for (int i = 1; i < n; i++) {
        sum += f(a + i * h);
    }
    return h * sum;
}

double simpson(Function f, double a, double b, int n) {
    if (n <= 0 || n % 2) {
        return NAN;
    }
    double h = (b - a) / n, sum = f(a) + f(b);
    // 奇数位置是每对小区间的中点，权重为 4。
    for (int i = 1; i < n; i++) {
        sum += (i % 2 ? 4 : 2) * f(a + i * h);
    }
    return h * sum / 3;
}

static double linear(double x) { return 2 * x; }
static double cube(double x) { return x * x * x; }

// 测试：反向积分与三次函数积分
static bool testIntegration(void) {
    return trapezoid(linear, 3, 1, 4) == -8 && simpson(cube, 0, 1, 2) == 0.25 &&
           isnan(simpson(cube, 0, 1, 3));
}

int main(void) {
    if (!testIntegration()) {
        fprintf(stderr, "反向积分与三次函数积分测试失败\n");
        return 1;
    }

    double pi = acos(-1.0);
    printf("分段数、梯形误差、辛普森误差\n");
    for (int n = 4; n <= 32; n *= 2) {
        printf("%d %.10g %.10g\n", n, fabs(trapezoid(sin, 0, pi, n) - 2),
               fabs(simpson(sin, 0, pi, n) - 2));
    }
    return 0;
}
