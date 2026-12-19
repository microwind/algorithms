/**
 * @desc
 * 最大公约数c++语言示例
 */
#include <cassert>
#include <cstdlib>
#include <iostream>

// 欧几里得算法每次递归都让第二个参数的绝对值变小。
long long gcd(int a, int b) {
  if (b == 0) {
    return std::abs(static_cast<long long>(a));
  }
  if (b == -1) {
    return 1;  // 避免 INT_MIN % -1 溢出。
  }
  return gcd(b, a % b);
}

void test() {
  assert(gcd(-48, 18) == 6);
  assert(gcd(0, 0) == 0);
  assert(gcd(56, 98) == 14);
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
