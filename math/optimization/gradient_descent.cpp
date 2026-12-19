/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 梯度下降 (Gradient Descent)
 *
 * 算法步骤：
 * 1. 从 w = b = 0 开始，计算每个预测误差 e = wx + b - y
 * 2. 对 ex 和 e 分别取均值，得到两个偏导数
 * 3. 沿负梯度更新，梯度足够小时停止，k 为迭代次数
 *
 * 参数：n 对观测值、学习率、梯度容差和更新上限
 * 返回：斜率、截距和实际更新次数
 *
 * 时间复杂度：O(nk)
 * 空间复杂度：O(1)
 */

#include <cmath>
#include <cstdio>
#include <vector>
using namespace std;

typedef struct {
    double slope, intercept;
    int steps;
} Fit;
bool gradientDescent(const vector<double> &xs, const vector<double> &ys, double rate, double tol,
                     int limit, Fit &result) {
    size_t n = xs.size();
    if (n != ys.size()) {
        return false;
    }
    if (n < 2 || rate <= 0 || tol <= 0 || !isfinite(rate) || !isfinite(tol) || limit < 0) {
        return false;
    }
    bool varies = false;
    for (size_t i = 1; i < n; i++) {
        if (xs[i] != xs[0]) {
            varies = true;
        }
    }
    if (!varies) {
        return false;
    }
    double w = 0, b = 0;
    for (int step = 0;; step++) {
        double dw = 0, db = 0;
        for (size_t i = 0; i < n; i++) {
            double error = w * xs[i] + b - ys[i];
            dw += error * xs[i];
            db += error;
        }
        dw /= n;
        db /= n;
        double norm = hypot(dw, db);
        if (!isfinite(norm)) {
            return false;
        }
        if (norm <= tol) {
            result = {w, b, step};
            return true;
        }
        if (step == limit) {
            return false;
        }
        // 两个偏导数使用同一批旧参数，计算完毕后同步更新。
        w -= rate * dw;
        b -= rate * db;
    }
}

// 测试：与最小二乘解析解对照
static bool testGradientDescent(void) {
    vector<double> xs = {0, 1, 2, 3}, ys = {1, 3, 4, 8};
    Fit result;
    return gradientDescent(xs, ys, 0.1, 1e-8, 5000, result) && fabs(result.slope - 2.2) < 1e-6 &&
           fabs(result.intercept - 0.7) < 1e-6 && !gradientDescent(xs, ys, 0.1, 1e-8, 1, result);
}

int main(void) {
    if (!testGradientDescent()) {
        fprintf(stderr, "与最小二乘解析解对照测试失败\n");
        return 1;
    }

    vector<double> xs = {0, 1, 2, 3}, ys = {1, 3, 4, 8};
    Fit result;
    if (!gradientDescent(xs, ys, 0.1, 1e-8, 5000, result)) {
        return 1;
    }
    printf("斜率、截距和更新次数：%.10f %.10f %d\n", result.slope, result.intercept, result.steps);
    return 0;
}
