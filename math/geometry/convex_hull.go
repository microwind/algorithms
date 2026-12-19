/**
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

package main

import (
	"fmt"
	"sort"
)

type Point struct{ X, Y float64 }

func cross(o, a, b Point) float64 {
	return (a.X-o.X)*(b.Y-o.Y) - (a.Y-o.Y)*(b.X-o.X)
}

func convexHull(points []Point) []Point {
	// 在副本上排序，避免改变调用方的点序。
	p := append([]Point(nil), points...)
	sort.Slice(p, func(i, j int) bool { return p[i].X < p[j].X || p[i].X == p[j].X && p[i].Y < p[j].Y })
	unique := p[:0]
	for _, v := range p {
		if len(unique) == 0 || v != unique[len(unique)-1] {
			unique = append(unique, v)
		}
	}
	n := len(unique)
	if n < 2 {
		return unique
	}
	var hull []Point
	for pass := 0; pass < 2; pass++ {
		start := len(hull)
		for i := 0; i < n; i++ {
			j := i
			if pass == 1 {
				j = n - 1 - i
			}
			v := unique[j]
			for len(hull) >= start+2 {
				k := len(hull)
				if cross(hull[k-2], hull[k-1], v) > 0 {
					break
				}
				hull = hull[:k-1]
			}
			hull = append(hull, v)
		}
		hull = hull[:len(hull)-1]
	}
	return hull
}

// 测试：共线点和重复点
func testConvexHull() {
	h := convexHull([]Point{{1, 1}, {0, 0}, {2, 2}, {1, 1}})
	if len(h) != 2 || h[0] != (Point{0, 0}) || h[1] != (Point{2, 2}) || len(convexHull(nil)) != 0 {
		panic("共线点和重复点测试失败")
	}
}

func main() {
	testConvexHull()
	fmt.Println("围栏拐点：", convexHull([]Point{{0, 0}, {2, 0}, {1, 1}, {2, 2}, {0, 2}, {1, 0}}))
}
