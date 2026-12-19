package main

/**
 * @desc
 * 进制转换go语言示例
 */
import "fmt"

func validBase(base uint64) bool {
	return base == 2 || base == 8 || base == 10 || base == 16
}

func convertBase(num string, from, to uint64) (string, error) {
	const digits = "0123456789ABCDEF"
	if num == "" || !validBase(from) || !validBase(to) {
		return "", fmt.Errorf("数字或进制有误")
	}

	// 从左往右逐位计算，A到F分别表示10到15
	var value uint64
	for _, item := range num {
		var digit uint64
		switch {
		case item >= '0' && item <= '9':
			digit = uint64(item - '0')
		case item >= 'A' && item <= 'F':
			digit = uint64(item - 'A' + 10)
		case item >= 'a' && item <= 'f':
			digit = uint64(item - 'a' + 10)
		default:
			return "", fmt.Errorf("数字有误")
		}
		if digit >= from || value > (^uint64(0)-digit)/from {
			return "", fmt.Errorf("数字超出进制范围或超过64位")
		}
		value = value*from + digit
	}

	// 先得到低位，从数组末尾往前存放余数
	var result [64]byte
	var i = len(result)
	for {
		i--
		result[i] = digits[value%to]
		value /= to
		if value == 0 {
			break
		}
	}
	return string(result[i:]), nil
}

func main() {
	var num = "10011100"
	for _, base := range []uint64{10, 8, 16} {
		result, err := convertBase(num, 2, base)
		if err != nil {
			panic(err)
		}
		binary, err := convertBase(result, base, 2)
		if err != nil {
			panic(err)
		}
		fmt.Printf("%s (2) = %s (%d) = %s (2)\n", num, result, base, binary)
	}
}

/*
go run base_conversion.go
10011100 (2) = 156 (10) = 10011100 (2)
10011100 (2) = 234 (8) = 10011100 (2)
10011100 (2) = 9C (16) = 10011100 (2)
*/
