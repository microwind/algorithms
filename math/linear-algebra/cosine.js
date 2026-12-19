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
 * 空间复杂度：O(n)
 */

function normalize(vector) {
    let scale = 0;
    for (const x of vector) {
        if (!Number.isFinite(x)) throw new RangeError("向量分量必须有限");
        scale = Math.max(scale, Math.abs(x));
    }
    if (scale === 0) throw new RangeError("零向量没有方向");
    // 缩放后每个分量的绝对值至多为 1，避免平方溢出。
    const scaled = vector.map(x => x / scale);
    const length = Math.sqrt(scaled.reduce((s, x) => s + x * x, 0));
    return scaled.map(x => x / length);
}

function cosine(a, b) {
    if (!a.length || a.length !== b.length) throw new RangeError("向量必须非空且等长");
    const u = normalize(a);
    const v = normalize(b);
    return u.reduce((sum, x, i) => sum + x * v[i], 0);
}

// 测试：余弦相似度与极大分量
function testCosine() {
    const assert = require("node:assert/strict");
    for (const [b, expected] of [[[1, 2], 1], [[2, -1], 0], [[-1, -2], -1]]) {
        assert.ok(Math.abs(cosine([1e200, 2e200], b) - expected) < 1e-12);
    }
    for (const a of [[], [1], [0, 0], [Infinity, 1]]) {
        assert.throws(() => cosine(a, [1, 2]), RangeError);
    }
}

if (require.main === module) {
    testCosine();
    const query = [1, 2, 0];
    for (const item of [[2, 4, 0], [0, 0, 1], [-1, -2, 0]]) {
        console.log(item, "余弦相似度：", cosine(query, item).toFixed(6));
    }
}
module.exports = { cosine };
