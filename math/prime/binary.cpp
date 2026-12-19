/**
 * @desc
 * 二进制与十进制转换c++语言示例
 */
#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

std::string toBinary(unsigned n) {
  std::string bits;
  // 除 2 取余先得到低位，最后反转。
  do {
    bits += n % 2 ? '1' : '0';
    n /= 2;
  } while (n);
  std::reverse(bits.begin(), bits.end());
  return bits;
}

unsigned fromBinary(const std::string& bits) {
  if (bits.empty()) {
    throw std::invalid_argument("二进制串不能为空");
  }
  unsigned value = 0;
  for (char bit : bits) {
    if (bit != '0' && bit != '1') {
      throw std::invalid_argument("非法二进制位");
    }
    if (value > std::numeric_limits<unsigned>::max() / 2)
      throw std::overflow_error("超出 unsigned 范围");
    value = value * 2 + (bit - '0');
  }
  return value;
}

void test() {
  assert(toBinary(0) == "0");
  assert(toBinary(20) == "10100");
  assert(fromBinary("0010100") == 20);
}

int main() {
  test();
  auto bits = toBinary(20);
  std::cout << "20 → " << bits << " → " << fromBinary(bits) << '\n';
}

/*
g++ -std=c++17 binary.cpp -o binary
./binary
20 → 10100 → 20
*/
