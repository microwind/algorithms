/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 数值积分 (Trapezoidal and Simpson's Rules)
 *
 * 算法步骤：
 * 1. 将区间等分为 n 段，步长 h = (b-a)/n
 * 2. 梯形法将端点权重减半，累加后乘 h
 * 3. 辛普森法每两段拟合抛物线，权重为 1,4,2,…,4,1，最后乘 h/3
 *
 * 参数：函数 f、积分上下限 a 和 b、正整数分段数 n
 * 返回：定积分近似值
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

package main

import (
	"fmt"
	"math"
)

func trapezoid(f func(float64) float64, a, b float64, n int) float64 {
	if n <= 0 {
		panic("分段数必须为正")
	}
	h := (b - a) / float64(n)
	sum := (f(a) + f(b)) / 2
	for i := 1; i < n; i++ {
		sum += f(a + float64(i)*h)
	}
	return h * sum
}

func simpson(f func(float64) float64, a, b float64, n int) float64 {
	if n <= 0 || n%2 != 0 {
		panic("辛普森法需要正偶数段")
	}
	h := (b - a) / float64(n)
	sum := f(a) + f(b)
	for i := 1; i < n; i++ {
		// 每两段的中点权重为 4。
		weight := 2.0
		if i%2 == 1 {
			weight = 4
		}
		sum += weight * f(a+float64(i)*h)
	}
	return h * sum / 3
}

// 测试：反向积分与三次函数积分
func testIntegration() {
	linear := func(x float64) float64 { return 2 * x }
	cube := func(x float64) float64 { return x * x * x }
	if trapezoid(linear, 3, 1, 4) != -8 || simpson(cube, 0, 1, 2) != 0.25 {
		panic("反向积分与三次函数积分测试失败")
	}
}

func main() {
	testIntegration()
	fmt.Println("分段数、梯形误差、辛普森误差")
	for n := 4; n <= 32; n *= 2 {
		fmt.Println(n, math.Abs(trapezoid(math.Sin, 0, math.Pi, n)-2), math.Abs(simpson(math.Sin, 0, math.Pi, n)-2))
	}
}
