/*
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

pub fn estimate_pi(n: u64, mut seed: u64) -> (f64, f64) {
    assert!(n > 0 && seed > 0 && seed < 2147483647, "采样数或种子无效");
    // 闭包只修改本次调用的局部种子。
    let mut uniform = || {
        seed = seed * 16807 % 2147483647;
        seed as f64 / 2147483647.
    };
    let mut hits = 0u64;
    for _ in 0..n {
        let (x, y) = (uniform(), uniform());
        if x * x + y * y <= 1. {
            hits += 1;
        }
    }
    let p = hits as f64 / n as f64;
    (4. * p, 4. * (p * (1. - p) / n as f64).sqrt())
}

// 测试：固定种子的估计值和标准误
fn test_estimate_pi() {
    let (pi, se) = estimate_pi(1000, 42);
    assert!((pi - 3.136).abs() < 1e-10 && (se - 0.05205289617).abs() < 1e-10);
}

fn main() {
    test_estimate_pi();
    println!("采样数、π 估计值和估计标准误");
    for n in [1000, 10000, 100000] {
        let (pi, error) = estimate_pi(n, 42);
        println!("{} {} {}", n, pi, error);
    }
}
