/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 牛顿迭代法 (Newton's Method)
 *
 * 算法步骤：
 * 1. 先检查残差，初值已是根时无需计算导数
 * 2. 用切线与横轴的交点 x - f(x)/f′(x) 更新 x
 * 3. 斜率为零或超过更新上限时报告失败，k 为实际迭代次数
 *
 * 参数：函数 f、导函数、初值、残差容差和更新上限
 * 返回：近似根和实际更新次数
 *
 * 时间复杂度：O(k)
 * 空间复杂度：O(1)
 */

package main

import (
	"fmt"
	"math"
)

func newton(f, derivative func(float64) float64, x, tol float64, limit int) (float64, int, error) {
	if !(tol > 0) || math.IsInf(tol, 0) || limit < 0 {
		return 0, 0, fmt.Errorf("容差或更新上限无效")
	}
	for step := 0; step <= limit; step++ {
		if math.IsInf(x, 0) || math.IsNaN(x) {
			break
		}
		y := f(x)
		if math.IsInf(y, 0) || math.IsNaN(y) {
			break
		}
		// 先检查残差，初值是重根时无需做除法。
		if math.Abs(y) <= tol {
			return x, step, nil
		}
		if step == limit {
			break
		}
		slope := derivative(x)
		if slope == 0 || math.IsInf(slope, 0) || math.IsNaN(slope) {
			return x, step, fmt.Errorf("切线斜率不可用")
		}
		x -= y / slope
	}
	return 0, 0, fmt.Errorf("迭代未收敛或数值非有限")
}

// 测试：求平方根和零斜率
func testNewton() {
	f := func(x float64) float64 { return x*x - 2 }
	d := func(x float64) float64 { return 2 * x }
	x, steps, err := newton(f, d, 1, 1e-10, 50)
	_, _, zeroSlope := newton(f, d, 0, 1e-10, 50)
	if err != nil || math.Abs(f(x)) > 1e-10 || steps != 4 || zeroSlope == nil {
		panic("求平方根和零斜率测试失败")
	}
}

func main() {
	testNewton()
	f := func(x float64) float64 { return x*x - 2 }
	d := func(x float64) float64 { return 2 * x }
	root, steps, err := newton(f, d, 1, 1e-10, 50)
	if err != nil {
		panic(err)
	}
	fmt.Println("近似根和更新次数：", root, steps)
}
