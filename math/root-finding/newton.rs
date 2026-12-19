/*
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 牛顿迭代法 (Newton's Method)
 *
 * 算法步骤：
 * 1. 先检查残差，初值已是根时无需计算导数
 * 2. 用切线与横轴的交点 x - f(x)/f′(x) 更新 x
 * 3. 斜率为零或超过更新上限时报告失败，k 为实际迭代次数
 *
 * 参数：函数 f、导函数、初值、残差容差和更新上限
 * 返回：近似根和实际更新次数
 *
 * 时间复杂度：O(k)
 * 空间复杂度：O(1)
 */

pub fn newton(
    f: fn(f64) -> f64,
    derivative: fn(f64) -> f64,
    mut x: f64,
    tol: f64,
    limit: usize,
) -> Result<(f64, usize), &'static str> {
    if !tol.is_finite() || tol <= 0. {
        return Err("容差须为有限正数");
    }
    for step in 0..=limit {
        if !x.is_finite() {
            return Err("迭代点非有限");
        }
        let y = f(x);
        if !y.is_finite() {
            return Err("函数值非有限");
        }
        // 先验根，避免在重根处计算 0/0。
        if y.abs() <= tol {
            return Ok((x, step));
        }
        if step == limit {
            break;
        }
        let slope = derivative(x);
        if !slope.is_finite() || slope == 0. {
            return Err("切线斜率不可用");
        }
        x -= y / slope;
    }
    Err("迭代次数耗尽，残差仍超过容差")
}

// 测试：求平方根和零斜率
fn test_newton() {
    let f = |x: f64| x * x - 2.;
    let d = |x: f64| 2. * x;
    let (root, steps) = newton(f, d, 1., 1e-10, 50).unwrap();
    assert!(f(root).abs() < 1e-10);
    assert_eq!(steps, 4);
    assert!(newton(f, d, 0., 1e-10, 50).is_err());
}

fn main() {
    test_newton();
    let result = newton(|x| x * x - 2., |x| 2. * x, 1., 1e-10, 50).expect("求根失败");
    println!("近似根和更新次数：{:?}", result);
}
