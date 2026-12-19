package main

/**
 * @desc
 * 杨辉三角与组合数go语言示例
 */
import "fmt"

func combinationDP(n, k int) int64 {
	if k < 0 || k > n {
		return 0
	}
	if n > 66 {
		panic("示例范围 n ≤ 66")
	}
	if k > n-k {
		k = n - k
	}
	row := make([]int64, k+1)
	row[0] = 1
	for i := 1; i <= n; i++ {
		// 倒序更新，左邻项仍是上一行的值。
		last := k
		if i < k {
			last = i
		}
		for j := last; j > 0; j-- {
			row[j] += row[j-1]
		}
	}
	return row[k]
}

func testCombination() {
	if combinationDP(0, 0) != 1 || combinationDP(10, 3) != 120 || combinationDP(5, 6) != 0 {
		panic("组合数计算错误")
	}
}

func main() {
	testCombination()
	for n := 0; n < 7; n++ {
		for k := 0; k <= n; k++ {
			fmt.Printf("%d ", combinationDP(n, k))
		}
		fmt.Println()
	}
}

/*
go run combination.go
1
1 1
1 2 1
1 3 3 1
1 4 6 4 1
1 5 10 10 5 1
1 6 15 20 15 6 1
*/
