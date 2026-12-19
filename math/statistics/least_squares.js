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

function fit(xs, ys) {
    const n = xs.length;
    if (n < 2 || n !== ys.length || !xs.every(Number.isFinite) || !ys.every(Number.isFinite)) {
        throw new RangeError("至少需要两对有限观测值");
    }
    if (xs.every(x => x === xs[0])) throw new RangeError("横坐标相同时无法确定唯一斜率");
    const mean = values => values.reduce((s, v) => s + v, 0) / n;
    const mx = mean(xs), my = mean(ys);
    // 先中心化，避免直接用平方和减去均值平方的倍数。
    let xx = 0, xy = 0;
    for (let i = 0; i < n; i++) {
        const dx = xs[i] - mx;
        xx += dx * dx;
        xy += dx * (ys[i] - my);
    }
    if (xx === 0) throw new RangeError("横坐标没有足够变化，无法确定斜率");
    const slope = xy / xx;
    return [slope, my - slope * mx];
}

// 测试：最小二乘拟合与退化数据
function testLeastSquares() {
    const assert = require("node:assert/strict");
    const [w, b] = fit([0, 1, 2, 3], [1, 3, 4, 8]);
    assert.ok(Math.abs(w-2.2) < 1e-10 && Math.abs(b-0.7) < 1e-10);
    assert.deepEqual(fit([0, 2], [4, 0]), [-2, 4]);
    assert.throws(() => fit([0.1, 0.1, 0.1], [1, 2, 3]), RangeError);
    assert.throws(() => fit([0, 1], [0]), RangeError);
}

if (require.main === module) {
    testLeastSquares();
    console.log("斜率和截距", fit([0, 1, 2, 3], [1, 3, 4, 8]));
}
module.exports = { fit };
