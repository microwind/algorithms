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

function estimatePi(n, seed = 42) {
    if (!Number.isSafeInteger(n) || n < 1) throw new RangeError("采样次数必须为正的安全整数");
    if (!Number.isInteger(seed) || seed < 1 || seed >= 2147483647) {
        throw new RangeError("种子应在 1 到 2147483646 之间");
    }

    // 与 Python 使用相同的 Park–Miller 序列，乘积在安全整数范围内。
    function uniform() {
        seed = seed * 16807 % 2147483647;
        return seed / 2147483647;
    }

    let hits = 0;
    for (let i = 0; i < n; i++) {
        const x = uniform(), y = uniform();
        if (x*x + y*y <= 1) hits++;
    }
    const p = hits / n;
    return [4*p, 4*Math.sqrt(p*(1-p) / n)];
}

// 测试：蒙特卡洛固定种子与标准误
function testEstimatePi() {
    const assert = require("node:assert/strict");
    const [value, error] = estimatePi(1000, 42);
    assert.equal(value, 3.136);
    assert.ok(Math.abs(error - 0.05205289617) < 1e-10);
    assert.deepEqual(estimatePi(1000), [value, error]);
    assert.notDeepEqual(estimatePi(1000, 7), [value, error]);
    assert.throws(() => estimatePi(0), RangeError);
    assert.throws(() => estimatePi(100, 0), RangeError);
}

if (require.main === module) {
    testEstimatePi();
    console.log("采样数、π 估计值和估计标准误");
    for (const n of [1000, 10000, 100000]) console.log(n, ...estimatePi(n));
}
module.exports = { estimatePi };
