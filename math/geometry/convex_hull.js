/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 二维凸包 (Andrew's Monotone Chain)
 *
 * 算法步骤：
 * 1. 按横坐标、纵坐标依次排序并去重
 * 2. 正向和反向各扫描一次，遇到非左转就弹出中间点
 * 3. 去掉两条链重合的端点，再拼接
 *
 * 参数：平面上的 n 个点
 * 返回：逆时针顶点序列，首点不重复，全共线时仅保留端点
 *
 * 时间复杂度：O(n log n)
 * 空间复杂度：O(n)
 */

function cross(o, a, b) {
    return (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0]);
}

function chain(points) {
    const result = [];
    for (const p of points) {
        // 仅保留左转，去掉右转点和共线的中间点。
        while (result.length >= 2 &&
            cross(result[result.length - 2], result[result.length - 1], p) <= 0) {
            result.pop();
        }
        result.push(p);
    }
    return result;
}

function convexHull(points) {
    const ordered = [...points].sort(([x, y], [u, v]) => x - u || y - v);
    const unique = ordered.filter(([x, y], i) =>
        i === 0 || x !== ordered[i - 1][0] || y !== ordered[i - 1][1]);
    if (unique.length < 2) return unique;
    const lower = chain(unique);
    const upper = chain(unique.reverse());
    // 两条链共享端点，各去掉末尾一个点。
    return lower.slice(0, -1).concat(upper.slice(0, -1));
}

// 测试：凸包保留逆时针顶点，排除重复点和边上中间点
function testConvexHull() {
    const assert = require("node:assert/strict");
    const corners = [[0, 0], [2, 0], [2, 2], [0, 2]];
    assert.deepEqual(convexHull([[1, 1], [2, 2], [1, 0], ...corners]), corners);
    assert.deepEqual(convexHull([]), []);
    assert.deepEqual(convexHull([[1, 1], [1, 1]]), [[1, 1]]);
    assert.deepEqual(convexHull([[1, 1], [2, 2], [0, 0]]), [[0, 0], [2, 2]]);
}

if (require.main === module) {
    testConvexHull();
    console.log("围栏拐点", convexHull([[0, 0], [2, 0], [1, 1], [2, 2], [0, 2], [1, 0]]));
}
module.exports = { convexHull, cross };
