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
  if (n == 0) {
    return 0;
  }

  // 每轮只保留相邻两项。
  long long previous = 0, current = 1;
  for (int i = 2; i <= n; ++i) {
    long long next = previous + current;
    previous = current;
    current = next;
  }
  return current;
}

void test() {
  assert(fibonacci(0) == 0);
  assert(fibonacci(92) == 7540113804746346429LL);
}

int main() {
  test();
  std::cout << "F(10) = " << fibonacci(10) << '\n';
}

/*
g++ -std=c++17 fibonacci.cpp -o fibonacci
./fibonacci
F(10) = 55
*/
