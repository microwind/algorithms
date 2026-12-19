/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 在线方差 (Welford's Algorithm)
 *
 * 算法步骤：
 * 1. 用当前值与旧均值的差更新均值
 * 2. 累加当前值相对新旧均值的两个差的乘积
 * 3. 总体方差除以 n，样本方差除以 n-1
 *
 * 参数：一组观测值和样本方差标记
 * 返回：均值和方差
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

package main

import "fmt"

func meanVariance(values []float64, sample bool) (float64, float64) {
	n := len(values)
	if n == 0 || (sample && n < 2) {
		panic("观测值数量不足")
	}
	var mean, m2 float64
	for i, x := range values {
		delta := x - mean
		mean += delta / float64(i+1)
		// 两个因子分别使用旧均值和新均值。
		m2 += delta * (x - mean)
	}
	if sample {
		n--
	}
	return mean, m2 / float64(n)
}

// 测试：总体方差和样本方差
func testVariance() {
	mean, v := meanVariance([]float64{1, 3}, false)
	_, sample := meanVariance([]float64{1, 3}, true)
	if mean != 2 || v != 1 || sample != 2 {
		panic("总体方差和样本方差测试失败")
	}
}

func main() {
	testVariance()
	mean, variance := meanVariance([]float64{10, 12, 14, 16}, false)
	fmt.Println("响应时间的均值与总体方差：", mean, variance)
}
