/*
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 高斯消元 (Gaussian Elimination)
 *
 * 算法步骤：
 * 1. 将增广矩阵每行除以该行系数的最大绝对值
 * 2. 逐列选择绝对值最大的可用主元，交换行并消去下方元素
 * 3. 从最后一行开始回代，依次求出各未知量
 *
 * 参数：n 阶方阵 A 和向量 b
 * 返回：方程组 Ax = b 的解，主元过小时报告失败
 *
 * 时间复杂度：O(n³)
 * 空间复杂度：O(n²)
 */

pub fn solve(a: &[Vec<f64>], b: &[f64]) -> Result<Vec<f64>, &'static str> {
    let n = a.len();
    if n == 0 || b.len() != n || a.iter().any(|r| r.len() != n) {
        return Err("需要方阵和等长的右端向量");
    }
    let mut rows = a.to_vec();
    for (row, &rhs) in rows.iter_mut().zip(b) {
        let scale = row.iter().map(|v| v.abs()).fold(0., f64::max);
        if scale == 0. || !rhs.is_finite() || !row.iter().all(|v| v.is_finite()) {
            return Err("系数行或右端项无效");
        }
        row.push(rhs);
        for v in row {
            *v /= scale;
        }
    }
    for k in 0..n {
        let mut pivot = k;
        for i in k + 1..n {
            if rows[i][k].abs() > rows[pivot][k].abs() {
                pivot = i;
            }
        }
        rows.swap(k, pivot);
        if rows[k][k].abs() <= 1e-12 {
            return Err("主元过小，无法可靠确定唯一解");
        }
        // 将主元行与需要修改的后续行分开借用。
        let (top, below) = rows.split_at_mut(k + 1);
        let base = &top[k];
        for row in below {
            let factor = row[k] / base[k];
            for j in k..=n {
                row[j] -= factor * base[j];
            }
        }
    }
    let mut x = vec![0.; n];
    for i in (0..n).rev() {
        let known: f64 = (i + 1..n).map(|j| rows[i][j] * x[j]).sum();
        x[i] = (rows[i][n] - known) / rows[i][i];
        if !x[i].is_finite() {
            return Err("结果超出浮点范围");
        }
    }
    Ok(x)
}

// 测试：交换主元行和奇异矩阵
fn test_gaussian() {
    assert_eq!(
        solve(&[vec![0., 2.], vec![1., 1.]], &[8., 7.]).unwrap(),
        vec![3., 4.]
    );
    assert!(solve(&[vec![1., 2.], vec![2., 4.]], &[3., 6.]).is_err());
}

fn main() {
    test_gaussian();
    let x = solve(&[vec![0., 2.], vec![1., 1.]], &[8., 7.]).expect("求解失败");
    println!("方程组的解：{:?}", x);
}
