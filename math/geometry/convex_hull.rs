/*
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 二维凸包 (Andrew's Monotone Chain)
 *
 * 算法步骤：
 * 1. 按横坐标、纵坐标依次排序并去重
 * 2. 正向和反向各扫描一次，遇到非左转就弹出中间点
 * 3. 去掉两条链重合的端点，再拼接
 *
 * 参数：平面上的 n 个点
 * 返回：逆时针顶点序列，首点不重复，全共线时仅保留端点
 *
 * 时间复杂度：O(n log n)
 * 空间复杂度：O(n)
 */

type Point = (i32, i32);

fn cross(o: Point, a: Point, b: Point) -> i128 {
    // 在相减前扩大整数类型，避免坐标差和乘积溢出。
    let dx = |p: Point| i128::from(p.0) - i128::from(o.0);
    let dy = |p: Point| i128::from(p.1) - i128::from(o.1);
    dx(a) * dy(b) - dy(a) * dx(b)
}

pub fn convex_hull(points: &[Point]) -> Vec<Point> {
    let mut ordered = points.to_vec();
    ordered.sort_unstable();
    ordered.dedup();
    if ordered.len() < 2 {
        return ordered;
    }
    let mut hull = Vec::new();
    for _ in 0..2 {
        let start = hull.len();
        for &p in &ordered {
            while hull.len() >= start + 2 {
                let n = hull.len();
                if cross(hull[n - 2], hull[n - 1], p) > 0 {
                    break;
                }
                hull.pop();
            }
            hull.push(p);
        }
        hull.pop();
        ordered.reverse();
    }
    hull
}

// 测试：共线点和重复点
fn test_convex_hull() {
    assert_eq!(
        convex_hull(&[(1, 1), (0, 0), (2, 2), (1, 1)]),
        vec![(0, 0), (2, 2)]
    );
    assert!(convex_hull(&[]).is_empty());
}

fn main() {
    test_convex_hull();
    println!(
        "围栏拐点：{:?}",
        convex_hull(&[(0, 0), (2, 0), (1, 1), (2, 2), (0, 2), (1, 0)])
    );
}
