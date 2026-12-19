package main

/**
 * @desc
 * 扩展欧几里得算法go语言示例
 */
import "fmt"

// 返回 g, x, y，满足 ax + by = g。
func extendedGCD(a, b int64) (int64, int64, int64) {
	if a < 0 || b < 0 {
		panic("需要非负整数")
	}
	if b == 0 {
		return a, 1, 0
	}
	g, x, y := extendedGCD(b, a%b)
	return g, y, x - (a/b)*y
}

func modInverse(a, m int64) (int64, bool) {
	if m <= 1 {
		return 0, false
	}
	g, x, _ := extendedGCD(a, m)
	if g != 1 {
		return 0, false
	}
	if x < 0 {
		x += m
	}
	return x, true
}

func testExtendedGCD() {
	g, x, y := extendedGCD(240, 46)
	inv, ok := modInverse(3, 11)
	if g != 2 || 240*x+46*y != g || !ok || inv != 4 {
		panic("扩展欧几里得计算错误")
	}
	if _, ok := modInverse(6, 9); ok {
		panic("不互质时没有逆元")
	}
}

func main() {
	testExtendedGCD()
	g, x, y := extendedGCD(240, 46)
	fmt.Printf("240 × %d + 46 × %d = %d\n", x, y, g)
	inv, _ := modInverse(3, 11)
	fmt.Println("3 在模 11 下的逆元 =", inv)
}

/*
go run extended_gcd.go
240 × -9 + 46 × 47 = 2
3 在模 11 下的逆元 = 4
*/
