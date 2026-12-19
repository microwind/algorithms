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

function meanVariance(values, sample = false) {
    let n = 0, mean = 0, m2 = 0;
    for (const x of values) {
        n++;
        const delta = x - mean;
        mean += delta / n;
        // 两个差值分别使用更新前和更新后的均值。
        m2 += delta * (x - mean);
    }
    if (!n || (sample && n < 2)) {
        throw new RangeError("总体方差至少需要一个值，样本方差至少需要两个值");
    }
    return [mean, m2 / (sample ? n - 1 : n)];
}

// 测试：在线方差支持一次性输入和样本修正
function testVariance() {
    const assert = require("node:assert/strict");
    assert.deepEqual(meanVariance([10, 12, 14, 16].values()), [13, 5]);
    assert.deepEqual(meanVariance([1e12-1, 1e12, 1e12+1], true), [1e12, 1]);
    assert.deepEqual(meanVariance([2]), [2, 0]);
    assert.throws(() => meanVariance([]), RangeError);
    assert.throws(() => meanVariance([2], true), RangeError);
}

if (require.main === module) {
    testVariance();
    console.log("响应时间的均值与总体方差", meanVariance([10, 12, 14, 16].values()));
}
module.exports = { meanVariance };
