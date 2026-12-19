/**
 * @desc
 * 绝对值c++语言示例
 */
#include <cassert>
#include <climits>
#include <iostream>

long long absoluteValue(int n) {
  // 先扩展到 64 位，避免直接对 INT_MIN 取负。
  return n < 0 ? -static_cast<long long>(n) : n;
}

void test() {
  assert(absoluteValue(0) == 0);
  assert(absoluteValue(INT_MIN) == -static_cast<long long>(INT_MIN));
}

int main() {
  test();
  std::cout << "|-12| = " << absoluteValue(-12) << '\n';
}

/*
g++ -std=c++17 abs.cpp -o abs
./abs
|-12| = 12
*/
