/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 余弦相似度 (Cosine Similarity)
 *
 * 算法步骤：
 * 1. 分别找到两个向量的最大分量绝对值
 * 2. 先缩放再计算模长，避免大数直接平方溢出
 * 3. 计算单位向量的点积，零向量没有方向
 *
 * 参数：两个长度为 n 的非零实向量
 * 返回：夹角余弦，同向约为 1，反向约为 -1
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

#include <cmath>
#include <cstdio>
#include <vector>
using namespace std;

double cosine(const vector<double> &a, const vector<double> &b) {
    size_t n = a.size();
    if (n != b.size()) {
        return NAN;
    }
    double sa = 0, sb = 0;
    for (size_t i = 0; i < n; i++) {
        if (!isfinite(a[i]) || !isfinite(b[i])) {
            return NAN;
        }
        sa = fmax(sa, fabs(a[i]));
        sb = fmax(sb, fabs(b[i]));
    }
    if (sa == 0 || sb == 0) {
        return NAN;
    }
    // 缩放因子在分子和分母中抵消，无需保存中间向量。
    double dot = 0, aa = 0, bb = 0;
    for (size_t i = 0; i < n; i++) {
        double x = a[i] / sa, y = b[i] / sb;
        dot += x * y;
        aa += x * x;
        bb += y * y;
    }
    return dot / (sqrt(aa) * sqrt(bb));
}

// 测试：大分量向量的方向
static bool testCosine(void) {
    return fabs(cosine({1e200, 2e200}, {1, 2}) - 1) < 1e-12 && isnan(cosine({0, 0}, {1, 2}));
}

int main(void) {
    if (!testCosine()) {
        fprintf(stderr, "大分量向量的方向测试失败\n");
        return 1;
    }

    vector<double> query = {1, 2, 0};
    vector<vector<double>> items = {{2, 4, 0}, {0, 0, 1}, {-1, -2, 0}};
    for (const auto &item : items) {
        printf("余弦相似度：%.6f\n", cosine(query, item));
    }
    return 0;
}
