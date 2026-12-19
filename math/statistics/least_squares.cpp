/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 一元线性回归 (Least Squares)
 *
 * 算法步骤：
 * 1. 分别计算 x 和 y 的均值
 * 2. 将中心化后的乘积和除以 x 的离差平方和，得到 w
 * 3. 由直线通过样本中心点求出 b，横坐标全相同时斜率不唯一
 *
 * 参数：n 对观测值 x 和 y
 * 返回：拟合直线 y = wx + b 的斜率和截距
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

#include <cmath>
#include <cstdio>
#include <vector>
using namespace std;

bool fit(const vector<double> &xs, const vector<double> &ys, double &w, double &b) {
    size_t n = xs.size();
    if (n != ys.size()) {
        return false;
    }
    if (n < 2) {
        return false;
    }
    double mx = 0, my = 0;
    bool varies = false;
    for (size_t i = 0; i < n; i++) {
        if (!isfinite(xs[i]) || !isfinite(ys[i])) {
            return false;
        }
        if (xs[i] != xs[0]) {
            varies = true;
        }
        mx += xs[i];
        my += ys[i];
    }
    if (!varies) {
        return false;
    }
    mx /= n;
    my /= n;
    double xx = 0, xy = 0;
    for (size_t i = 0; i < n; i++) {
        double dx = xs[i] - mx;
        xx += dx * dx;
        xy += dx * (ys[i] - my);
    }
    if (xx == 0) {
        return false;
    }
    double slope = xy / xx;
    w = slope;
    b = my - slope * mx;
    return isfinite(slope) && isfinite(b);
}

// 测试：拟合带噪声的直线
static bool testLeastSquares(void) {
    vector<double> xs = {0, 1, 2, 3}, ys = {1, 3, 4, 8};
    double w, b;
    return fit(xs, ys, w, b) && fabs(w - 2.2) < 1e-10 && fabs(b - 0.7) < 1e-10;
}

int main(void) {
    if (!testLeastSquares()) {
        fprintf(stderr, "拟合带噪声的直线测试失败\n");
        return 1;
    }

    vector<double> xs = {0, 1, 2, 3}, ys = {1, 3, 4, 8};
    double w, b;
    if (!fit(xs, ys, w, b)) {
        return 1;
    }
    printf("斜率和截距：%g %g\n", w, b);
    return 0;
}
