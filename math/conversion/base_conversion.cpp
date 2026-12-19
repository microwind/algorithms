/**
 * @desc
 * 进制转换c++语言示例
 */
#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <stdexcept>

bool valid_base(int base) {
  return base == 2 || base == 8 || base == 10 || base == 16;
}

std::string convert_base(const std::string &num, int from, int to) {
  const std::string digits = "0123456789ABCDEF";
  if (num.empty() || !valid_base(from) || !valid_base(to)) {
    throw std::invalid_argument("数字或进制有误");
  }

  // 从左往右读，如十六进制9C，即9 * 16 + 12
  uint64_t value = 0;
  for (unsigned char item : num) {
    size_t digit = digits.find(std::toupper(item));
    if (digit >= (size_t)from) {
      throw std::invalid_argument("数字超出进制范围");
    }
    if (value > (UINT64_MAX - digit) / from) {
      throw std::overflow_error("超出64位范围");
    }
    value = value * from + digit;
  }

  // 每次除以目标进制数，将余数逆序排列
  std::string result;
  do {
    result += digits[value % to];
    value /= to;
  } while (value > 0);
  std::reverse(result.begin(), result.end());
  return result;
}

int main() {
  std::string num = "10011100";
  for (int base : {10, 8, 16}) {
    std::string result = convert_base(num, 2, base);
    std::string binary = convert_base(result, base, 2);
    std::cout << num << " (2) = " << result << " (" << base << ") = "
              << binary << " (2)" << std::endl;
  }
}

/*
g++ -std=c++17 base_conversion.cpp -o base_conversion
./base_conversion
10011100 (2) = 156 (10) = 10011100 (2)
10011100 (2) = 234 (8) = 10011100 (2)
10011100 (2) = 9C (16) = 10011100 (2)
*/
