/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 在线方差 (Welford's Algorithm)
 *
 * 算法步骤：
 * 1. 用当前值与旧均值的差更新均值
 * 2. 累加当前值相对新旧均值的两个差的乘积
 * 3. 总体方差除以 n，样本方差除以 n-1
 *
 * 参数：一组观测值和样本方差标记
 * 返回：均值和方差
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

bool meanVariance(const double values[], size_t n, bool sample, double *mean, double *variance) {
    if (!n || (sample && n < 2)) {
        return false;
    }
    double avg = 0, m2 = 0;
    for (size_t i = 0; i < n; i++) {
        double delta = values[i] - avg;
        avg += delta / (i + 1);
        // delta 记录旧均值的偏差，第二个因子使用新均值。
        m2 += delta * (values[i] - avg);
    }
    *mean = avg;
    *variance = m2 / (sample ? n - 1 : n);
    return true;
}

// 测试：总体方差和样本方差
static bool testVariance(void) {
    double a[] = {1, 3}, m, v;
    return meanVariance(a, 2, false, &m, &v) && m == 2 && v == 1 &&
           meanVariance(a, 2, true, &m, &v) && v == 2 && !meanVariance(a, 1, true, &m, &v);
}

int main(void) {
    if (!testVariance()) {
        fprintf(stderr, "总体方差和样本方差测试失败\n");
        return 1;
    }

    double mean, variance;
    double values[] = {10, 12, 14, 16};
    if (!meanVariance(values, 4, false, &mean, &variance)) {
        return 1;
    }
    printf("响应时间的均值与总体方差：%g %g\n", mean, variance);
    return 0;
}
