/**
 * @desc
 * 牛顿迭代求平方根c++语言示例
 */
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

double sqrtNewton(double n) {
  if (n < 0 || !std::isfinite(n)) {
    throw std::domain_error("需要非负有限数");
  }
  if (n == 0) {
    return 0;
  }

  // 取 x 与 n/x 的中点，用相对误差判断是否收敛。
  double x = n >= 1 ? n : 1;
  while (true) {
    double next = (x + n / x) / 2;
    if (std::abs(next - x) <= 1e-12 * x) {
      return next;
    }
    x = next;
  }
}

void test() {
  assert(sqrtNewton(0) == 0);
  assert(std::abs(sqrtNewton(0.25) - 0.5) < 1e-12);
}

int main() {
  test();
  std::cout << "√2 = " << sqrtNewton(2) << '\n';
}

/*
g++ -std=c++17 sqrt.cpp -o sqrt
./sqrt
√2 = 1.41421
*/
