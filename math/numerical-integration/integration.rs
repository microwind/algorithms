/*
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

pub fn trapezoid(f: fn(f64) -> f64, a: f64, b: f64, n: usize) -> f64 {
    assert!(n > 0, "分段数必须为正");
    let h = (b - a) / n as f64;
    let mut sum = (f(a) + f(b)) / 2.;
    for i in 1..n {
        sum += f(a + i as f64 * h);
    }
    h * sum
}

pub fn simpson(f: fn(f64) -> f64, a: f64, b: f64, n: usize) -> f64 {
    assert!(n > 0 && n % 2 == 0, "辛普森法需要正偶数段");
    let h = (b - a) / n as f64;
    let mut sum = f(a) + f(b);
    for i in 1..n {
        // 两段共享的中点权重为 4。
        let weight = if i % 2 == 1 { 4. } else { 2. };
        sum += weight * f(a + i as f64 * h);
    }
    h * sum / 3.
}

// 测试：反向积分与三次函数积分
fn test_integration() {
    assert_eq!(trapezoid(|x| 2. * x, 3., 1., 4), -8.);
    assert_eq!(simpson(|x| x * x * x, 0., 1., 2), 0.25);
}

fn main() {
    test_integration();
    use std::f64::consts::PI;
    println!("分段数、梯形误差、辛普森误差");
    for n in [4, 8, 16, 32] {
        println!(
            "{} {} {}",
            n,
            (trapezoid(f64::sin, 0., PI, n) - 2.).abs(),
            (simpson(f64::sin, 0., PI, n) - 2.).abs()
        );
    }
}
