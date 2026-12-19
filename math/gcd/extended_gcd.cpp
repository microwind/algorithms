/**
 * @desc
 * 扩展欧几里得算法c++语言示例
 */
#include <cassert>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <tuple>

// 示例输入为非负 32 位整数。
std::tuple<long long, long long, long long> extendedGcd(int a, int b) {
  if (a < 0 || b < 0) {
    throw std::invalid_argument("需要非负整数");
  }
  if (b == 0) {
    return {a, 1, 0};
  }
  auto [g, x, y] = extendedGcd(b, a % b);
  // 将 a % b = a - (a / b) * b 代回，得到 a 和 b 的系数。
  return {g, y, x - (a / b) * y};
}

std::optional<int> modInverse(int a, int m) {
  if (m <= 1) {
    return std::nullopt;
  }
  auto [g, x, y] = extendedGcd(a, m);
  if (g != 1) {
    return std::nullopt;
  }
  return (x % m + m) % m;
}

void test() {
  assert(modInverse(3, 11) == 4);
  assert(!modInverse(6, 9));
}

int main() {
  test();
  auto [g, x, y] = extendedGcd(240, 46);
  assert(g == 2 && 240 * x + 46 * y == g);
  std::cout << "240 × " << x << " + 46 × " << y << " = " << g << '\n';
  std::cout << "3 在模 11 下的逆元 = " << modInverse(3, 11).value() << '\n';
}

/*
g++ -std=c++17 extended_gcd.cpp -o extended_gcd
./extended_gcd
240 × -9 + 46 × 47 = 2
3 在模 11 下的逆元 = 4
*/
