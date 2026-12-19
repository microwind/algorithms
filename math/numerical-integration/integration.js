/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 数值积分 (Trapezoidal and Simpson's Rules)
 *
 * 算法步骤：
 * 1. 将区间等分为 n 段，步长 h = (b-a)/n
 * 2. 梯形法将端点权重减半，累加后乘 h
 * 3. 辛普森法每两段拟合抛物线，权重为 1,4,2,…,4,1，最后乘 h/3
 *
 * 参数：函数 f、积分上下限 a 和 b、正整数分段数 n
 * 返回：定积分近似值
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

function step(a, b, n) {
    if (!Number.isSafeInteger(n) || n <= 0) throw new RangeError("分段数必须为正整数");
    return (b - a) / n;
}

function trapezoid(f, a, b, n) {
    const h = step(a, b, n);
    // 内部点由两个梯形共用，端点权重减半。
    let sum = f(a) / 2 + f(b) / 2;
    for (let i = 1; i < n; i++) sum += f(a + i * h);
    return h * sum;
}

function simpson(f, a, b, n) {
    const h = step(a, b, n);
    if (n % 2) throw new RangeError("辛普森法要求偶数段");
    let sum = f(a) + f(b);
    for (let i = 1; i < n; i++) {
        // 每两段拟合一条抛物线，内部点权重交替为 4 和 2。
        sum += (i % 2 ? 4 : 2) * f(a + i * h);
    }
    return h / 3 * sum;
}

// 测试：反向积分、已知积分与非法分段
function testIntegration() {
    const assert = require("node:assert/strict");
    for (const integrate of [trapezoid, simpson]) {
        assert.equal(integrate(x => 2*x, 3, 1, 4), -8);
        assert.ok(Math.abs(integrate(Math.sin, 0, Math.PI, 1024) - 2) < 1e-5);
        for (const n of [0, -2, 2.5]) {
            assert.throws(() => integrate(Math.sin, 0, 1, n), RangeError);
        }
    }
    assert.equal(simpson(x => x**3, 0, 1, 2), 0.25);
    assert.throws(() => simpson(Math.sin, 0, 1, 3), RangeError);
}

if (require.main === module) {
    testIntegration();
    console.log("分段数、梯形误差、辛普森误差");
    for (const n of [4, 8, 16, 32]) {
        console.log(n, Math.abs(trapezoid(Math.sin, 0, Math.PI, n) - 2),
            Math.abs(simpson(Math.sin, 0, Math.PI, n) - 2));
    }
}
module.exports = { trapezoid, simpson };
