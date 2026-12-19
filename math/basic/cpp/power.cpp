/**
 * @desc
 * 幂运算c++语言示例
 */
#include <cassert>
#include <iostream>
#include <stdexcept>

double power(double base, int exponent) {
  long long n = exponent;
  // 负指数先取底数的倒数，再按正指数累乘。
  if (n < 0) {
    if (base == 0) {
      throw std::domain_error("零不能取负次幂");
    }
    base = 1 / base;
    n = -n;
  }
  double result = 1;
  for (long long i = 0; i < n; ++i) {
    result *= base;
  }
  return result;
}

void test() {
  assert(power(2, -3) == 0.125);
  assert(power(5, 0) == 1);
}

int main() {
  test();
  std::cout << "2^10 = " << power(2, 10) << '\n';
}

/*
g++ -std=c++17 power.cpp -o power
./power
2^10 = 1024
*/
