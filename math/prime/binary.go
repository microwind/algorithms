package main

/**
 * @desc
 * 二进制与十进制转换go语言示例
 */
import "fmt"

func toBinary(n uint64) string {
	if n == 0 {
		return "0"
	}
	// 从缓冲区末尾向前写入余数，省去反转操作。
	var bits [64]byte
	i := len(bits)
	for n > 0 {
		i--
		bits[i] = '0' + byte(n%2)
		n /= 2
	}
	return string(bits[i:])
}

func fromBinary(bits string) (uint64, bool) {
	var value uint64
	for _, bit := range bits {
		if (bit != '0' && bit != '1') || value > ^uint64(0)/2 {
			return 0, false
		}
		value = value*2 + uint64(bit-'0')
	}
	return value, len(bits) > 0
}

func testBinary() {
	n, ok := fromBinary("0010100")
	if !ok || n != 20 || toBinary(0) != "0" || toBinary(20) != "10100" {
		panic("二进制转换错误")
	}
	if _, ok := fromBinary("102"); ok {
		panic("应拒绝非法字符")
	}
}

func main() {
	testBinary()
	bits := toBinary(20)
	n, _ := fromBinary(bits)
	fmt.Println("20 →", bits, "→", n)
}

/*
go run binary.go
20 → 10100 → 20
*/
