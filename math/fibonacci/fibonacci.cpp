/**
 * @desc
 * 斐波那契数列c++语言示例
 */
#include <cassert>
#include <iostream>
#include <stdexcept>

long long fibonacci(int n) {
  if (n < 0 || n > 92) {
    throw std::out_of_range("需要 0 ≤ n ≤ 92");
  }
  if (n < 2) {
    return n;
  }

  // 用前两项的和生成下一项。
  long long a = 0, b = 1;
  for (int i = 2; i <= n; ++i) {
    long long next = a + b;
    a = b;
    b = next;
  }
  return b;
}

void test() {
  assert(fibonacci(0) == 0);
  assert(fibonacci(10) == 55);
}

int main() {
  test();
  for (int i = 0; i <= 10; ++i) {
    std::cout << "F(" << i << ") = " << fibonacci(i) << '\n';
  }
}

/*
g++ -std=c++17 fibonacci.cpp -o fibonacci
./fibonacci
F(0) = 0
F(1) = 1
F(2) = 1
F(3) = 2
F(4) = 3
F(5) = 5
F(6) = 8
F(7) = 13
F(8) = 21
F(9) = 34
F(10) = 55
*/
