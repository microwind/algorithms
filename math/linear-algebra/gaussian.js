/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 高斯消元 (Gaussian Elimination)
 *
 * 算法步骤：
 * 1. 将增广矩阵每行除以该行系数的最大绝对值
 * 2. 逐列选择绝对值最大的可用主元，交换行并消去下方元素
 * 3. 从最后一行开始回代，依次求出各未知量
 *
 * 参数：n 阶方阵 A 和向量 b
 * 返回：方程组 Ax = b 的解，主元过小时报告失败
 *
 * 时间复杂度：O(n³)
 * 空间复杂度：O(n²)
 */

function solve(a, b) {
    const n = a.length;
    if (!n || b.length !== n || a.some(row => row.length !== n)) {
        throw new RangeError("需要非空方阵和等长的右端向量");
    }
    const rows = a.map((row, i) => {
        const scale = row.reduce((s, v) => Math.max(s, Math.abs(v)), 0);
        if (!scale || !row.every(Number.isFinite) || !Number.isFinite(b[i])) {
            throw new RangeError("检查全零系数行或非有限输入");
        }
        return [...row.map(v => v / scale), b[i] / scale];
    });

    for (let k = 0; k < n; k++) {
        let pivot = k;
        for (let i = k + 1; i < n; i++) {
            if (Math.abs(rows[i][k]) > Math.abs(rows[pivot][k])) pivot = i;
        }
        [rows[k], rows[pivot]] = [rows[pivot], rows[k]];
        if (Math.abs(rows[k][k]) <= 1e-12) {
            throw new RangeError("主元过小，无法可靠确定唯一解");
        }
        for (let i = k + 1; i < n; i++) {
            const factor = rows[i][k] / rows[k][k];
            for (let j = k; j <= n; j++) rows[i][j] -= factor * rows[k][j];
        }
    }

    // 逆序回代。
    const x = Array(n);
    for (let i = n - 1; i >= 0; i--) {
        let rhs = rows[i][n];
        for (let j = i + 1; j < n; j++) rhs -= rows[i][j] * x[j];
        x[i] = rhs / rows[i][i];
        if (!Number.isFinite(x[i])) throw new RangeError("计算超出浮点范围");
    }
    return x;
}

// 测试：高斯消元换行、回代与奇异矩阵
function testGaussian() {
    const assert = require("node:assert/strict");
    const a = [[0, 2], [1, 1]];
    assert.deepEqual(solve(a, [8, 7]), [3, 4]);
    assert.deepEqual(a, [[0, 2], [1, 1]]);
    assert.deepEqual(solve([[1e-20]], [2e-20]), [2]);
    const matrix = [[2, 1, -1], [-3, -1, 2], [-2, 1, 2]];
    const rhs = [8, -11, -3];
    const x = solve(matrix, rhs);
    matrix.forEach((row, i) => {
        const value = row.reduce((s, a, j) => s + a*x[j], 0);
        assert.ok(Math.abs(value - rhs[i]) < 1e-10);
    });
    assert.throws(() => solve([[1, 2], [2, 4]], [3, 6]), RangeError);
    assert.throws(() => solve([[1, 2]], [1]), RangeError);
}

if (require.main === module) {
    testGaussian();
    console.log("2y = 8, x + y = 7：", solve([[0, 2], [1, 1]], [8, 7]));
}
module.exports = { solve };
