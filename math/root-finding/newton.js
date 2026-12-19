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

function newton(f, derivative, x, tol = 1e-10, limit = 50) {
    if (!Number.isFinite(tol) || tol <= 0 || !Number.isSafeInteger(limit) || limit < 0) {
        throw new RangeError("容差须为有限正数，迭代上限须为非负整数");
    }
    for (let step = 0; step <= limit; step++) {
        if (!Number.isFinite(x)) throw new RangeError("迭代点非有限");
        const y = f(x);
        if (!Number.isFinite(y)) throw new RangeError("函数值非有限");
        // 先验根，避免在重根处计算 0/0。
        if (Math.abs(y) <= tol) return [x, step];
        if (step === limit) break;
        const slope = derivative(x);
        if (!Number.isFinite(slope) || slope === 0) throw new RangeError("切线斜率不可用");
        x -= y / slope;
    }
    throw new RangeError("迭代次数耗尽，残差仍超过容差");
}

// 测试：牛顿法处理重根、水平切线与周期振荡
function testNewton() {
    const assert = require("node:assert/strict");
    const [root, steps] = newton(x => x*x-2, x => 2*x, 1);
    assert.ok(Math.abs(root - Math.SQRT2) < 1e-10);
    assert.equal(steps, 4);
    assert.deepEqual(newton(x => x*x, x => 2*x, 0), [0, 0]);
    assert.throws(() => newton(x => x*x-2, x => 2*x, 0), RangeError);
    assert.throws(() => newton(x => x**3-2*x+2, x => 3*x*x-2, 0), RangeError);
    assert.throws(() => newton(Math.abs, Math.abs, 1, 0), RangeError);
}

if (require.main === module) {
    testNewton();
    console.log("√2 和更新次数：", newton(x => x*x - 2, x => 2*x, 1));
}
module.exports = { newton };
