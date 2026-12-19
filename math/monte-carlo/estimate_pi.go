/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 蒙特卡洛估算圆周率 (Monte Carlo)
 *
 * 算法步骤：
 * 1. 每次从伪随机序列中取两个数作为单位正方形内的坐标
 * 2. 统计 x² + y² ≤ 1 的命中比例 p
 * 3. 四分之一圆的面积为 π/4，用 4p 估算 π
 *
 * 参数：采样次数 n 和随机种子
 * 返回：π 的估计值与估计标准误
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

package main

import (
	"fmt"
	"math"
)

func estimatePi(n int, seed int64) (float64, float64) {
	if n <= 0 || seed <= 0 || seed >= 2147483647 {
		panic("采样数或种子无效")
	}
	// 仅修改局部种子，同一输入可复现。
	uniform := func() float64 {
		seed = seed * 16807 % 2147483647
		return float64(seed) / 2147483647
	}
	hits := 0
	for i := 0; i < n; i++ {
		x, y := uniform(), uniform()
		if x*x+y*y <= 1 {
			hits++
		}
	}
	p := float64(hits) / float64(n)
	return 4 * p, 4 * math.Sqrt(p*(1-p)/float64(n))
}

// 测试：固定种子的估计值和标准误
func testEstimatePi() {
	pi, se := estimatePi(1000, 42)
	if pi != 3.136 || math.Abs(se-0.05205289617) > 1e-10 {
		panic("固定种子的估计值和标准误测试失败")
	}
}

func main() {
	testEstimatePi()
	fmt.Println("采样数、π 估计值和估计标准误")
	for n := 1000; n <= 100000; n *= 10 {
		pi, se := estimatePi(n, 42)
		fmt.Println(n, pi, se)
	}
}
