/**
 * @desc
 * 各位数字求和c++语言示例
 */
#include <cassert>
#include <cstdlib>
#include <iostream>

int digitSum(int n) {
  int sum = 0;
  // 每次只对个位取绝对值，负数也能逐位处理。
  while (n != 0) {
    sum += std::abs(n % 10);
    n /= 10;
  }
  return sum;
}

void test() {
  assert(digitSum(0) == 0);
  assert(digitSum(-12345) == 15);
}

int main() {
  test();
  std::cout << "12345 的各位数字之和 = " << digitSum(12345) << '\n';
}

/*
g++ -std=c++17 digit_sum.cpp -o digit_sum
./digit_sum
12345 的各位数字之和 = 15
*/
