/*
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 梯度下降 (Gradient Descent)
 *
 * 算法步骤：
 * 1. 从 w = b = 0 开始，计算每个预测误差 e = wx + b - y
 * 2. 对 ex 和 e 分别取均值，得到两个偏导数
 * 3. 沿负梯度更新，梯度足够小时停止，k 为迭代次数
 *
 * 参数：n 对观测值、学习率、梯度容差和更新上限
 * 返回：斜率、截距和实际更新次数
 *
 * 时间复杂度：O(nk)
 * 空间复杂度：O(1)
 */

pub fn gradient_descent(
    xs: &[f64],
    ys: &[f64],
    rate: f64,
    tol: f64,
    limit: usize,
) -> Result<(f64, f64, usize), &'static str> {
    if xs.len() < 2 || xs.len() != ys.len() || xs.iter().all(|&x| x == xs[0]) {
        return Err("观测值不足或横坐标相同");
    }
    if !rate.is_finite() || rate <= 0. || !tol.is_finite() || tol <= 0. {
        return Err("学习率和容差须为有限正数");
    }
    let n = xs.len() as f64;
    let (mut w, mut b) = (0., 0.);
    for step in 0..=limit {
        let (mut dw, mut db) = (0., 0.);
        for (&x, &y) in xs.iter().zip(ys) {
            let error = w * x + b - y;
            dw += error * x;
            db += error;
        }
        dw /= n;
        db /= n;
        let norm = dw.hypot(db);
        if !norm.is_finite() {
            return Err("梯度非有限");
        }
        if norm <= tol {
            return Ok((w, b, step));
        }
        if step == limit {
            break;
        }
        // 同一轮的梯度都用旧参数计算。
        w -= rate * dw;
        b -= rate * db;
    }
    Err("梯度下降未收敛")
}

// 测试：与最小二乘解析解对照
fn test_gradient_descent() {
    let xs = [0., 1., 2., 3.];
    let ys = [1., 3., 4., 8.];
    let (w, b, _) = gradient_descent(&xs, &ys, 0.1, 1e-8, 5000).unwrap();
    assert!((w - 2.2).abs() < 1e-6 && (b - 0.7).abs() < 1e-6);
    assert!(gradient_descent(&xs, &ys, 0.1, 1e-8, 1).is_err());
}

fn main() {
    test_gradient_descent();
    let result =
        gradient_descent(&[0., 1., 2., 3.], &[1., 3., 4., 8.], 0.1, 1e-8, 5000).expect("拟合失败");
    println!("斜率、截距和更新次数：{:?}", result);
}
