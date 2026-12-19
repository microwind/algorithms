/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 蒙特卡洛估算圆周率 (Monte Carlo)
 *
 * 算法步骤：
 * 1. 每次从伪随机序列中取两个数作为单位正方形内的坐标
 * 2. 统计 x² + y² ≤ 1 的命中比例 p
 * 3. 四分之一圆的面积为 π/4，用 4p 估算 π
 *
 * 参数：采样次数 n 和随机种子
 * 返回：π 的估计值与估计标准误
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

// 使用足够宽的整数保存乘积，避免对随机序列引入溢出。
double uniform(long long *seed) {
    *seed = (*seed) * 16807 % 2147483647;
    return *seed / 2147483647.0;
}

bool estimatePi(int n, long long seed, double *pi, double *error) {
    if (n <= 0 || seed <= 0 || seed >= 2147483647) {
        return false;
    }
    int hits = 0;
    for (int i = 0; i < n; i++) {
        double x = uniform(&seed);
        double y = uniform(&seed);
        if (x * x + y * y <= 1) {
            hits++;
        }
    }
    double p = (double)hits / n;
    *pi = 4 * p;
    *error = 4 * sqrt(p * (1 - p) / n);
    return true;
}

// 测试：固定种子的估计值和标准误
static bool testEstimatePi(void) {
    double pi, se;
    return estimatePi(1000, 42, &pi, &se) && fabs(pi - 3.136) < 1e-10 &&
           fabs(se - 0.05205289617) < 1e-10;
}

int main(void) {
    if (!testEstimatePi()) {
        fprintf(stderr, "固定种子的估计值和标准误测试失败\n");
        return 1;
    }

    printf("采样数、π 估计值和估计标准误\n");
    for (int n = 1000; n <= 100000; n *= 10) {
        double pi, error;
        if (!estimatePi(n, 42, &pi, &error)) {
            return 1;
        }
        printf("%d %.8f %.10g\n", n, pi, error);
    }
    return 0;
}
