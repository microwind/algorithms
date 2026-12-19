/**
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

package main

import (
	"fmt"
	"math"
)

func gradientDescent(xs, ys []float64, rate, tol float64, limit int) (float64, float64, int, error) {
	if len(xs) < 2 || len(xs) != len(ys) || !(rate > 0 && tol > 0) || math.IsInf(rate, 0) || math.IsInf(tol, 0) || limit < 0 {
		return 0, 0, 0, fmt.Errorf("输入或迭代参数无效")
	}
	var varies bool
	for _, x := range xs {
		varies = varies || x != xs[0]
	}
	if !varies {
		return 0, 0, 0, fmt.Errorf("横坐标相同，斜率不唯一")
	}
	n := float64(len(xs))
	var w, b float64
	for step := 0; step <= limit; step++ {
		var dw, db float64
		for i, x := range xs {
			e := w*x + b - ys[i]
			dw += e * x
			db += e
		}
		dw /= n
		db /= n
		norm := math.Hypot(dw, db)
		if math.IsInf(norm, 0) || math.IsNaN(norm) {
			break
		}
		if norm <= tol {
			return w, b, step, nil
		}
		if step == limit {
			break
		}
		// 一轮内的所有观测共用同一组参数。
		w -= rate * dw
		b -= rate * db
	}
	return 0, 0, 0, fmt.Errorf("未收敛，检查学习率和迭代上限")
}

// 测试：与最小二乘解析解对照
func testGradientDescent() {
	xs, ys := []float64{0, 1, 2, 3}, []float64{1, 3, 4, 8}
	w, b, _, err := gradientDescent(xs, ys, 0.1, 1e-8, 5000)
	_, _, _, early := gradientDescent(xs, ys, 0.1, 1e-8, 1)
	if err != nil || math.Abs(w-2.2) > 1e-6 || math.Abs(b-0.7) > 1e-6 || early == nil {
		panic("与最小二乘解析解对照测试失败")
	}
}

func main() {
	testGradientDescent()
	w, b, steps, err := gradientDescent([]float64{0, 1, 2, 3}, []float64{1, 3, 4, 8}, 0.1, 1e-8, 5000)
	if err != nil {
		panic(err)
	}
	fmt.Println("斜率、截距和更新次数：", w, b, steps)
}
