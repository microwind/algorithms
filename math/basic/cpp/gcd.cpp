/**
 * @desc
 * 最大公约数c++语言示例
 */
#include <cassert>
#include <cstdlib>
#include <iostream>

long long gcd(int a, int b) {
  long long x = std::abs(static_cast<long long>(a));
  long long y = std::abs(static_cast<long long>(b));
  // 用余数替换被除数，公约数集合保持不变。
  while (y != 0) {
    long long remainder = x % y;
    x = y;
    y = remainder;
  }
  return x;
}

void test() {
  assert(gcd(-48, 18) == 6);
  assert(gcd(0, 9) == 9);
}

int main() {
  test();
  std::cout << "gcd(48, 18) = " << gcd(48, 18) << '\n';
}

/*
g++ -std=c++17 gcd.cpp -o gcd
./gcd
gcd(48, 18) = 6
*/
