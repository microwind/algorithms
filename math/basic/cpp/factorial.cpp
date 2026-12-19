/**
 * @desc
 * 阶乘c++语言示例
 */
#include <cassert>
#include <iostream>
#include <stdexcept>

long long factorial(int n) {
  // 21! 超出有符号 64 位整数范围，0! 则取空积 1。
  if (n < 0 || n > 20) {
    throw std::out_of_range("需要 0 ≤ n ≤ 20");
  }
  long long product = 1;
  for (int i = 2; i <= n; ++i) {
    product *= i;
  }
  return product;
}

void test() {
  assert(factorial(0) == 1);
  assert(factorial(20) == 2432902008176640000LL);
}

int main() {
  test();
  std::cout << "5! = " << factorial(5) << '\n';
}

/*
g++ -std=c++17 factorial.cpp -o factorial
./factorial
5! = 120
*/
