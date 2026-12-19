/*
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 在线方差 (Welford's Algorithm)
 *
 * 算法步骤：
 * 1. 用当前值与旧均值的差更新均值
 * 2. 累加当前值相对新旧均值的两个差的乘积
 * 3. 总体方差除以 n，样本方差除以 n-1
 *
 * 参数：一组观测值和样本方差标记
 * 返回：均值和方差
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

pub fn mean_variance(values: &[f64], sample: bool) -> (f64, f64) {
    let n = values.len();
    assert!(n > usize::from(sample), "观测值数量不足");
    let (mut mean, mut m2) = (0., 0.);
    for (i, &x) in values.iter().enumerate() {
        let delta = x - mean;
        mean += delta / (i + 1) as f64;
        // 第二个差值基于新均值。
        m2 += delta * (x - mean);
    }
    (mean, m2 / (n - usize::from(sample)) as f64)
}

// 测试：总体方差和样本方差
fn test_variance() {
    assert_eq!(mean_variance(&[1., 3.], false), (2., 1.));
    assert_eq!(mean_variance(&[1., 3.], true), (2., 2.));
}

fn main() {
    test_variance();
    println!(
        "响应时间的均值与总体方差：{:?}",
        mean_variance(&[10., 12., 14., 16.], false)
    );
}
