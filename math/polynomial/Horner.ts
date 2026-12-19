/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 秦九韶算法 (Horner's Method)
 *
 * 算法步骤：
 * 1. 从最高次系数开始，将当前多项式记为 P
 * 2. 每读入一个系数 a，更新为 xP + a
 * 3. 先用旧值计算 P + xP′，再更新多项式值
 *
 * 参数：降幂排列的系数和求值点 x，缺项补零
 * 返回：多项式值和一阶导数
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

function horner(coefficients: number[], x: number): [number, number] {
    if (!coefficients.length) throw new RangeError("至少需要一个系数");
    let value = coefficients[0];
    let derivative = 0;
    for (let i = 1; i < coefficients.length; i++) {
        // (xP + a)' = P + xP'，先使用旧的 P。
        derivative = derivative * x + value;
        value = value * x + coefficients[i];
    }
    return [value, derivative];
}

// 测试：常数多项式与缺项多项式
function testHorner(): void {
    const [c, d] = horner([7], 2);
    const [value, slope] = horner([2, 0, -3, 5], 2);
    if (c !== 7 || d !== 0 || value !== 15 || slope !== 21) {
        throw new Error("常数多项式与缺项多项式测试失败");
    }
}

function main(): void {
    testHorner();
    console.log("2x³ - 3x + 5 在 x=2 处的值和导数：", horner([2, 0, -3, 5], 2));
}

main();
