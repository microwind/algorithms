/**
 * Copyright © https://github.com/microwind All rights reserved.
 * @author: jarryli@gmail.com
 * @version: 1.0
 *
 * 数学算法 - 余弦相似度 (Cosine Similarity)
 *
 * 算法步骤：
 * 1. 分别找到两个向量的最大分量绝对值
 * 2. 先缩放再计算模长，避免大数直接平方溢出
 * 3. 计算单位向量的点积，零向量没有方向
 *
 * 参数：两个长度为 n 的非零实向量
 * 返回：夹角余弦，同向约为 1，反向约为 -1
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */

package main

import (
	"fmt"
	"math"
)

func cosine(a, b []float64) float64 {
	if len(a) != len(b) {
		panic("向量必须等长")
	}
	var sa, sb float64
	for i := range a {
		sa = math.Max(sa, math.Abs(a[i]))
		sb = math.Max(sb, math.Abs(b[i]))
	}
	if sa == 0 || sb == 0 || math.IsInf(sa, 0) || math.IsInf(sb, 0) || math.IsNaN(sa) || math.IsNaN(sb) {
		panic("需要非零有限向量")
	}
	// 缩放后直接累加，避免创建两个临时切片。
	var dot, aa, bb float64
	for i := range a {
		x, y := a[i]/sa, b[i]/sb
		dot += x * y
		aa += x * x
		bb += y * y
	}
	return dot / (math.Sqrt(aa) * math.Sqrt(bb))
}

// 测试：大分量向量的方向
func testCosine() {
	v := cosine([]float64{1e200, 2e200}, []float64{1, 2})
	if !(math.Abs(v-1) < 1e-12) || cosine([]float64{1, 0}, []float64{0, 1}) != 0 {
		panic("大分量向量的方向测试失败")
	}
}

func main() {
	testCosine()
	query := []float64{1, 2, 0}
	for _, item := range [][]float64{{2, 4, 0}, {0, 0, 1}, {-1, -2, 0}} {
		fmt.Printf("余弦相似度：%.6f\n", cosine(query, item))
	}
}
