/*
 * 数学算法 - 进制转换 (Base Conversion)
 * 二进制与十进制、八进制、十六进制相互转换
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

static bool valid_base(unsigned base) {
    return base == 2 || base == 8 || base == 10 || base == 16;
}

// 64 位无符号整数最多需要 64 个二进制位，另留一位给字符串结束符。
bool convert_base(const char *text, unsigned from, unsigned to, char output[65]) {
    const char digits[] = "0123456789ABCDEF";
    if (!valid_base(from) || !valid_base(to) || !text || !*text) return false;

    uint64_t value = 0;
    for (; *text; ++text) {
        const char *p = strchr(digits, toupper((unsigned char)*text));
        if (!p) return false;
        unsigned digit = (unsigned)(p - digits);
        // 在乘加之前检查溢出。
        if (digit >= from || value > (UINT64_MAX - digit) / from) return false;
        value = value * from + digit;
    }

    // 除基取余先得到低位，逆序写出。零也需要输出一位。
    char reverse[64];
    size_t count = 0;
    do {
        reverse[count++] = digits[value % to];
        value /= to;
    } while (value);
    for (size_t i = 0; i < count; ++i) output[i] = reverse[count - 1 - i];
    output[count] = '\0';
    return true;
}

int main(void) {
    char result[65], bits[65];
    assert(convert_base("000", 2, 16, result) && strcmp(result, "0") == 0);
    assert(!convert_base("102", 2, 10, result));
    assert(!convert_base("18446744073709551616", 10, 2, result));

    const unsigned bases[] = {10, 8, 16};
    const char *expected[] = {"156", "234", "9C"};
    for (int i = 0; i < 3; ++i) {
        if (!convert_base("10011100", 2, bases[i], result) ||
            !convert_base(result, bases[i], 2, bits)) return 1;
        if (strcmp(result, expected[i]) || strcmp(bits, "10011100")) return 1;
        printf("10011100 (2) = %s (%u) = %s (2)\n", result, bases[i], bits);
    }
    return 0;
}

/*
cc base_conversion.c -o base_conversion
./base_conversion
10011100 (2) = 156 (10) = 10011100 (2)
10011100 (2) = 234 (8) = 10011100 (2)
10011100 (2) = 9C (16) = 10011100 (2)
*/
