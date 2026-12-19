/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 秦九韶算法 (Horner's Method)
 *
 * 算法步骤：
 * 1. 从最高次系数开始，将当前多项式记为 P
 * 2. 每读入一个系数 a，更新为 xP + a
 * 3. 先用旧值计算 P + xP′，再更新多项式值
 *
 * 参数：降幂排列的系数和求值点 x，缺项补零
 * 返回：多项式值和一阶导数
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

package main

import "fmt"

func horner(coefficients []float64, x float64) (float64, float64) {
	if len(coefficients) == 0 {
		panic("至少需要一个系数")
	}
	value, derivative := coefficients[0], 0.0
	for _, a := range coefficients[1:] {
		// 同时赋值，右侧读取的是上一轮的值。
		value, derivative = value*x+a, derivative*x+value
	}
	return value, derivative
}

// 测试：常数多项式与缺项多项式
func testHorner() {
	v, d := horner([]float64{7}, 2)
	p, s := horner([]float64{2, 0, -3, 5}, 2)
	if v != 7 || d != 0 || p != 15 || s != 21 {
		panic("常数多项式与缺项多项式测试失败")
	}
}

func main() {
	testHorner()
	value, d := horner([]float64{2, 0, -3, 5}, 2)
	fmt.Println("多项式值和一阶导数：", value, d)
}
