/*
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 一元线性回归 (Least Squares)
 *
 * 算法步骤：
 * 1. 分别计算 x 和 y 的均值
 * 2. 将中心化后的乘积和除以 x 的离差平方和，得到 w
 * 3. 由直线通过样本中心点求出 b，横坐标全相同时斜率不唯一
 *
 * 参数：n 对观测值 x 和 y
 * 返回：拟合直线 y = wx + b 的斜率和截距
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

pub fn fit(xs: &[f64], ys: &[f64]) -> (f64, f64) {
    let n = xs.len();
    assert!(n >= 2 && n == ys.len(), "至少需要两对观测值");
    assert!(xs.iter().any(|&x| x != xs[0]), "横坐标相同，斜率不唯一");
    let mx = xs.iter().sum::<f64>() / n as f64;
    let my = ys.iter().sum::<f64>() / n as f64;
    // 先中心化，再计算离差乘积和。
    let (mut xx, mut xy) = (0., 0.);
    for (&x, &y) in xs.iter().zip(ys) {
        let dx = x - mx;
        xx += dx * dx;
        xy += dx * (y - my);
    }
    let w = xy / xx;
    let b = my - w * mx;
    assert!(w.is_finite() && b.is_finite(), "拟合结果非有限");
    (w, b)
}

// 测试：拟合带噪声的直线
fn test_least_squares() {
    let (w, b) = fit(&[0., 1., 2., 3.], &[1., 3., 4., 8.]);
    assert!((w - 2.2).abs() < 1e-10 && (b - 0.7).abs() < 1e-10);
}

fn main() {
    test_least_squares();
    println!(
        "斜率和截距：{:?}",
        fit(&[0., 1., 2., 3.], &[1., 3., 4., 8.])
    );
}
