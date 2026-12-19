/**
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

package main

import (
	"fmt"
	"math"
)

func solve(a [][]float64, b []float64) ([]float64, error) {
	n := len(a)
	if n == 0 || len(b) != n {
		return nil, fmt.Errorf("矩阵与右端向量维度不符")
	}
	rows := make([][]float64, n)
	for i, row := range a {
		if len(row) != n {
			return nil, fmt.Errorf("需要方阵")
		}
		var scale float64
		for _, v := range row {
			scale = math.Max(scale, math.Abs(v))
		}
		if scale == 0 || math.IsInf(scale, 0) || math.IsNaN(scale) {
			return nil, fmt.Errorf("系数行无效")
		}
		rows[i] = make([]float64, n+1)
		for j, v := range row {
			rows[i][j] = v / scale
		}
		rows[i][n] = b[i] / scale
	}
	for k := 0; k < n; k++ {
		pivot := k
		for i := k + 1; i < n; i++ {
			if math.Abs(rows[i][k]) > math.Abs(rows[pivot][k]) {
				pivot = i
			}
		}
		rows[k], rows[pivot] = rows[pivot], rows[k]
		if math.Abs(rows[k][k]) <= 1e-12 {
			return nil, fmt.Errorf("主元过小，无法可靠确定唯一解")
		}
		for i := k + 1; i < n; i++ {
			factor := rows[i][k] / rows[k][k]
			for j := k; j <= n; j++ {
				rows[i][j] -= factor * rows[k][j]
			}
		}
	}
	// 从最后一行回代，扣除已知项。
	x := make([]float64, n)
	for i := n - 1; i >= 0; i-- {
		rhs := rows[i][n]
		for j := i + 1; j < n; j++ {
			rhs -= rows[i][j] * x[j]
		}
		x[i] = rhs / rows[i][i]
		if math.IsInf(x[i], 0) || math.IsNaN(x[i]) {
			return nil, fmt.Errorf("结果超出浮点范围")
		}
	}
	return x, nil
}

// 测试：交换主元行和奇异矩阵
func testGaussian() {
	x, err := solve([][]float64{{0, 2}, {1, 1}}, []float64{8, 7})
	_, singular := solve([][]float64{{1, 2}, {2, 4}}, []float64{3, 6})
	if err != nil || x[0] != 3 || x[1] != 4 || singular == nil {
		panic("交换主元行和奇异矩阵测试失败")
	}
}

func main() {
	testGaussian()
	x, err := solve([][]float64{{0, 2}, {1, 1}}, []float64{8, 7})
	if err != nil {
		panic(err)
	}
	fmt.Println("方程组的解：", x)
}
