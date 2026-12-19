/**
 * @desc
 * 乘法c++语言示例
 */
#include <cassert>
#include <iostream>

long long multiply(int a, int b) {
  // 两个 32 位整数的积可能需要 64 位保存。
  return static_cast<long long>(a) * b;
}

void test() {
  assert(multiply(-3, 4) == -12);
  assert(multiply(50000, 50000) == 2500000000LL);
}

int main() {
  test();
  std::cout << "12 × 8 = " << multiply(12, 8) << '\n';
}

/*
g++ -std=c++17 multiplication.cpp -o multiplication
./multiplication
12 × 8 = 96
*/
