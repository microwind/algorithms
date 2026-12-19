package main

/**
 * @desc
 * 阶乘go语言示例
 */
import "fmt"

func factorial(n int) int64 {
	// 21! 超出 int64 的表示范围。
	if n < 0 || n > 20 {
		panic("需要 0 ≤ n ≤ 20")
	}
	result := int64(1)
	for i := 2; i <= n; i++ {
		result *= int64(i)
	}
	return result
}

func testFactorial() {
	if factorial(0) != 1 || factorial(5) != 120 {
		panic("阶乘计算错误")
	}
}

func main() {
	testFactorial()
	for n := 0; n <= 5; n++ {
		fmt.Printf("%d! = %d", n, factorial(n))
		if n > 0 {
			fmt.Print(" = 1")
		}
		for i := 2; i <= n; i++ {
			fmt.Printf(" × %d", i)
		}
		fmt.Println()
	}
}

/*
go run factorial.go
0! = 1
1! = 1 = 1
2! = 2 = 1 × 2
3! = 6 = 1 × 2 × 3
4! = 24 = 1 × 2 × 3 × 4
5! = 120 = 1 × 2 × 3 × 4 × 5
*/
