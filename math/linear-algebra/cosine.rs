/*
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 余弦相似度 (Cosine Similarity)
 *
 * 算法步骤：
 * 1. 分别找到两个向量的最大分量绝对值
 * 2. 先缩放再计算模长，避免大数直接平方溢出
 * 3. 计算单位向量的点积，零向量没有方向
 *
 * 参数：两个长度为 n 的非零实向量
 * 返回：夹角余弦，同向约为 1，反向约为 -1
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

pub fn cosine(a: &[f64], b: &[f64]) -> f64 {
    assert_eq!(a.len(), b.len(), "向量必须等长");
    let scale = |v: &[f64]| {
        assert!(v.iter().all(|x| x.is_finite()), "分量必须有限");
        let max = v.iter().map(|x| x.abs()).fold(0.0, f64::max);
        assert!(max > 0., "需要非零向量");
        max
    };
    let (sa, sb) = (scale(a), scale(b));
    let (mut dot, mut aa, mut bb) = (0., 0., 0.);
    // 就地计算缩放后的点积和长度平方，不保存临时向量。
    for (&x, &y) in a.iter().zip(b) {
        let (u, v) = (x / sa, y / sb);
        dot += u * v;
        aa += u * u;
        bb += v * v;
    }
    dot / (aa.sqrt() * bb.sqrt())
}

// 测试：大分量向量的方向
fn test_cosine() {
    assert!((cosine(&[1e200, 2e200], &[1., 2.]) - 1.).abs() < 1e-12);
    assert_eq!(cosine(&[1., 0.], &[0., 1.]), 0.);
}

fn main() {
    test_cosine();
    for item in [[2., 4., 0.], [0., 0., 1.], [-1., -2., 0.]] {
        println!("余弦相似度：{:.6}", cosine(&[1., 2., 0.], &item));
    }
}
