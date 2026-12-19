/**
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

package main

import (
	"fmt"
	"math"
)

func fit(xs, ys []float64) (float64, float64) {
	if len(xs) < 2 || len(xs) != len(ys) {
		panic("至少需要两对观测值")
	}
	var mx, my float64
	var varies bool
	for i, x := range xs {
		varies = varies || x != xs[0]
		mx += x
		my += ys[i]
	}
	mx /= float64(len(xs))
	my /= float64(len(xs))
	// 先中心化，再计算离差乘积和。
	var xx, xy float64
	for i, x := range xs {
		dx := x - mx
		xx += dx * dx
		xy += dx * (ys[i] - my)
	}
	if !varies || xx == 0 {
		panic("无法确定唯一斜率")
	}
	w := xy / xx
	b := my - w*mx
	if math.IsInf(w, 0) || math.IsInf(b, 0) || math.IsNaN(w) || math.IsNaN(b) {
		panic("拟合结果非有限")
	}
	return w, b
}

// 测试：拟合带噪声的直线
func testLeastSquares() {
	w, b := fit([]float64{0, 1, 2, 3}, []float64{1, 3, 4, 8})
	if math.Abs(w-2.2) > 1e-10 || math.Abs(b-0.7) > 1e-10 {
		panic("拟合带噪声的直线测试失败")
	}
}

func main() {
	testLeastSquares()
	w, b := fit([]float64{0, 1, 2, 3}, []float64{1, 3, 4, 8})
	fmt.Println("斜率和截距：", w, b)
}
