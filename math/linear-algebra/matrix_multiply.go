/**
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

package main

import "fmt"

func multiply(a, b [][]float64) [][]float64 {
	if len(a) == 0 || len(b) == 0 || len(b[0]) == 0 {
		panic("矩阵不能为空")
	}
	k, n := len(b), len(b[0])
	for _, row := range b {
		if len(row) != n {
			panic("右矩阵各行必须等长")
		}
	}
	result := make([][]float64, len(a))
	for i, row := range a {
		if len(row) != k {
			panic("左矩阵列数必须等于右矩阵行数")
		}
		result[i] = make([]float64, n)
		// 每个左矩阵元素决定右矩阵对应行的权重。
		for t, v := range row {
			for j, y := range b[t] {
				result[i][j] += v * y
			}
		}
	}
	return result
}

// 测试：非方阵相乘
func testMatrixMultiply() {
	m := multiply([][]float64{{2, 1, 0}, {0, 1, 3}}, [][]float64{{5, 1}, {8, 2}, {4, 3}})
	if m[0][0] != 18 || m[0][1] != 4 || m[1][0] != 20 || m[1][1] != 11 {
		panic("非方阵相乘测试失败")
	}
}

func main() {
	testMatrixMultiply()
	orders := [][]float64{{2, 1, 0}, {0, 1, 3}}
	goods := [][]float64{{5, 1}, {8, 2}, {4, 3}}
	fmt.Println("每单的总价与总重：", multiply(orders, goods))
}
