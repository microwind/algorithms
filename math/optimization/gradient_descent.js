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

function gradientDescent(xs, ys, rate = 0.1, tol = 1e-8, limit = 5000) {
    const n = xs.length;
    if (n < 2 || n !== ys.length || !xs.every(Number.isFinite) || !ys.every(Number.isFinite)) {
        throw new RangeError("至少需要两对有限观测值");
    }
    if (xs.every(x => x === xs[0])) throw new RangeError("横坐标相同时无法确定唯一斜率");
    if (![rate, tol].every(v => Number.isFinite(v) && v > 0)) {
        throw new RangeError("学习率和容差须为有限正数");
    }
    if (!Number.isSafeInteger(limit) || limit < 0) throw new RangeError("迭代上限须为非负整数");

    let w = 0, b = 0;
    for (let step = 0; step <= limit; step++) {
        let dw = 0, db = 0;
        for (let i = 0; i < n; i++) {
            const error = w * xs[i] + b - ys[i];
            dw += error * xs[i];
            db += error;
        }
        // 损失为均方误差的一半，以同一组旧参数计算两个梯度。
        dw /= n;
        db /= n;
        const norm = Math.hypot(dw, db);
        if (!Number.isFinite(norm)) throw new RangeError("梯度非有限，请减小学习率或缩放输入");
        if (norm <= tol) return [w, b, step];
        if (step === limit) break;
        w -= rate * dw;
        b -= rate * db;
    }
    throw new RangeError("迭代次数耗尽，梯度仍超过容差");
}

// 测试：梯度下降与解析解一致，拒绝无效学习率并报告不收敛
function testGradientDescent() {
    const assert = require("node:assert/strict");
    const xs = [0, 1, 2, 3], ys = [1, 3, 4, 8];
    const result = gradientDescent(xs, ys);
    assert.ok(result[2] > 0);
    // 与同一组数据的最小二乘解析解对照。
    [2.2, 0.7].forEach((v, i) => assert.ok(Math.abs(v-result[i]) < 1e-6));
    assert.throws(() => gradientDescent(xs, ys, 0), RangeError);
    assert.throws(() => gradientDescent(xs, ys, 0.1, 1e-8, 1), RangeError);
    assert.throws(() => gradientDescent(xs, ys, 10), RangeError);
}

if (require.main === module) {
    testGradientDescent();
    console.log("斜率、截距和更新次数", gradientDescent([0, 1, 2, 3], [1, 3, 4, 8]));
}
module.exports = { gradientDescent };
