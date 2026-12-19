/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 秦九韶算法 (Horner's Method)
 *
 * 算法步骤：
 * 1. 从最高次系数开始，将当前多项式记为 P
 * 2. 每读入一个系数 a，更新为 xP + a
 * 3. 先用旧值计算 P + xP′，再更新多项式值
 *
 * 参数：降幂排列的系数和求值点 x，缺项补零
 * 返回：多项式值和一阶导数
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

bool horner(const double coefficients[], size_t n, double x, double *value, double *derivative) {
    if (!n) {
        return false;
    }
    double p = coefficients[0], d = 0;
    for (size_t i = 1; i < n; i++) {
        // 先求导，避免覆盖旧的多项式值。
        d = d * x + p;
        p = p * x + coefficients[i];
    }
    *value = p;
    *derivative = d;
    return true;
}

// 测试：常数多项式与缺项多项式
static bool testHorner(void) {
    double a[] = {7}, b[] = {2, 0, -3, 5}, v, d;
    return horner(a, 1, 2, &v, &d) && v == 7 && d == 0 && horner(b, 4, 2, &v, &d) && v == 15 &&
           d == 21;
}

int main(void) {
    if (!testHorner()) {
        fprintf(stderr, "常数多项式与缺项多项式测试失败\n");
        return 1;
    }

    double value, derivative;
    double a[] = {2, 0, -3, 5};
    if (!horner(a, 4, 2, &value, &derivative)) {
        return 1;
    }
    printf("多项式值和一阶导数：%g %g\n", value, derivative);
    return 0;
}
