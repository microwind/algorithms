/**
 * @desc
 * 阶乘c++语言示例
 */
#include <cassert>
#include <iostream>
#include <stdexcept>

long long factorial(int n) {
  if (n < 0 || n > 20) {
    throw std::out_of_range("需要 0 ≤ n ≤ 20");
  }
  // 从 1 开始累乘，自然包含 0! = 1。
  long long result = 1;
  for (int i = 2; i <= n; ++i) {
    result *= i;
  }
  return result;
}

void test() {
  assert(factorial(0) == 1);
  assert(factorial(5) == 120);
}

int main() {
  test();
  for (int n = 0; n <= 5; ++n) {
    std::cout << n << "! = " << factorial(n);
    for (int i = 1; i <= n; ++i) {
      std::cout << (i == 1 ? " = " : " × ") << i;
    }
    std::cout << '\n';
  }
}

/*
g++ -std=c++17 factorial.cpp -o factorial
./factorial
0! = 1
1! = 1 = 1
2! = 2 = 1 × 2
3! = 6 = 1 × 2 × 3
4! = 24 = 1 × 2 × 3 × 4
5! = 120 = 1 × 2 × 3 × 4 × 5
*/
