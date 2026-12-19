/*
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

pub fn horner(coefficients: &[f64], x: f64) -> (f64, f64) {
    let (&first, rest) = coefficients.split_first().expect("至少需要一个系数");
    let (mut value, mut derivative) = (first, 0.0);
    for &a in rest {
        // 更新导数需要上一轮的多项式值。
        derivative = derivative * x + value;
        value = value * x + a;
    }
    (value, derivative)
}

// 测试：常数多项式与缺项多项式
fn test_horner() {
    assert_eq!(horner(&[7.], 2.), (7., 0.));
    assert_eq!(horner(&[2., 0., -3., 5.], 2.), (15., 21.));
}

fn main() {
    test_horner();
    println!("多项式值和一阶导数：{:?}", horner(&[2., 0., -3., 5.], 2.));
}
