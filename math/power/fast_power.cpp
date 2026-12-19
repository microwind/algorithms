/**
 * @desc
 * 快速幂c++语言示例
 */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>

// mod 为 0 时计算普通幂，乘法前检查结果是否能用 64 位保存。
std::uint64_t fastPower(std::uint64_t base, unsigned exponent, std::uint32_t mod = 0) {
  auto multiply = [mod](std::uint64_t a, std::uint64_t b) {
    if (mod) {
      return a * b % mod;
    }
    if (b && a > std::numeric_limits<std::uint64_t>::max() / b)
      throw std::overflow_error("幂超出 64 位范围");
    return a * b;
  };
  if (mod) {
    base %= mod;
  }
  std::uint64_t result = mod == 1 ? 0 : 1;
  while (exponent) {
    // 指数最低位为 1 时，当前幂参与累乘。
    if (exponent & 1) {
      result = multiply(result, base);
    }
    exponent >>= 1;
    if (exponent) {
      base = multiply(base, base);
    }
  }
  return result;
}

void test() {
  assert(fastPower(2, 10) == 1024);
  assert(fastPower(2, 0, 1) == 0);
  assert(fastPower(2, 100, 1000000007) == 976371285);
}

int main() {
  test();
  std::cout << "2^100 mod 1000000007 = " << fastPower(2, 100, 1000000007) << '\n';
}

/*
g++ -std=c++17 fast_power.cpp -o fast_power
./fast_power
2^100 mod 1000000007 = 976371285
*/
