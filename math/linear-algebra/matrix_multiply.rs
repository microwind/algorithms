/*
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 矩阵乘法 (Matrix Multiplication)
 *
 * 算法步骤：
 * 1. 检查两个矩阵的公共维度 k
 * 2. 固定 A 的第 i 行和 B 的第 j 列
 * 3. 累加 k 个对应元素的乘积，得到结果的第 i 行第 j 列
 *
 * 参数：m×k 矩阵 A 和 k×n 矩阵 B
 * 返回：m×n 的乘积矩阵
 *
 * 时间复杂度：O(mkn)
 * 空间复杂度：O(mn)
 */

pub fn multiply(a: &[Vec<f64>], b: &[Vec<f64>]) -> Vec<Vec<f64>> {
    assert!(
        !a.is_empty() && !b.is_empty() && !b[0].is_empty(),
        "矩阵不能为空"
    );
    let n = b[0].len();
    assert!(
        a.iter().all(|r| r.len() == b.len()) && b.iter().all(|r| r.len() == n),
        "矩阵维度不匹配"
    );
    let mut result = vec![vec![0.; n]; a.len()];
    // 将 B 的行按 A 的系数加权，累加到对应结果行。
    for (row, out) in a.iter().zip(&mut result) {
        for (&weight, source) in row.iter().zip(b) {
            for (cell, &v) in out.iter_mut().zip(source) {
                *cell += weight * v;
            }
        }
    }
    result
}

// 测试：非方阵相乘
fn test_matrix_multiply() {
    let result = multiply(
        &[vec![2., 1., 0.], vec![0., 1., 3.]],
        &[vec![5., 1.], vec![8., 2.], vec![4., 3.]],
    );
    assert_eq!(result, vec![vec![18., 4.], vec![20., 11.]]);
}

fn main() {
    test_matrix_multiply();
    let orders = [vec![2., 1., 0.], vec![0., 1., 3.]];
    let goods = [vec![5., 1.], vec![8., 2.], vec![4., 3.]];
    println!("每单的总价与总重：{:?}", multiply(&orders, &goods));
}
