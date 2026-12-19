/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 矩阵乘法 (Matrix Multiplication)
 *
 * 算法步骤：
 * 1. 检查两个矩阵的公共维度 k
 * 2. 固定 A 的第 i 行和 B 的第 j 列
 * 3. 累加 k 个对应元素的乘积，得到结果的第 i 行第 j 列
 *
 * 参数：m×k 矩阵 A 和 k×n 矩阵 B
 * 返回：m×n 的乘积矩阵
 *
 * 时间复杂度：O(mkn)
 * 空间复杂度：O(mn)
 */

function shape(matrix) {
    if (!matrix.length || !matrix[0].length ||
        matrix.some(row => row.length !== matrix[0].length)) {
        throw new RangeError("矩阵必须非空且各行等长");
    }
    return [matrix.length, matrix[0].length];
}

function multiply(a, b) {
    const [m, k] = shape(a);
    const [rows, n] = shape(b);
    if (k !== rows) throw new RangeError("左矩阵列数必须等于右矩阵行数");

    // 每行独立分配，避免多行引用同一个数组。
    const result = Array.from({ length: m }, () => Array(n).fill(0));
    for (let i = 0; i < m; i++) {
        for (let j = 0; j < n; j++) {
            for (let t = 0; t < k; t++) {
                result[i][j] += a[i][t] * b[t][j];
            }
        }
    }
    return result;
}

// 测试：矩阵乘法与形状检查
function testMatrixMultiply() {
    const assert = require("node:assert/strict");
    assert.deepEqual(multiply([[2, 1, 0], [0, 1, 3]], [[5, 1], [8, 2], [4, 3]]),
        [[18, 4], [20, 11]]);
    for (const a of [[], [[]], [[1, 2]], [[1], [2, 3]]]) {
        assert.throws(() => multiply(a, [[1]]), RangeError);
    }
}

if (require.main === module) {
    testMatrixMultiply();
    const orders = [[2, 1, 0], [0, 1, 3]];
    console.log("每单的总价与总重", multiply(orders, [[5, 1], [8, 2], [4, 3]]));
}
module.exports = { multiply };
