/**
 * @desc
 * 阶乘法求组合数c++语言示例
 */
#include <cassert>
#include <iostream>
#include <stdexcept>

long long factorial(int n) {
  if (n < 0 || n > 20) {
    throw std::out_of_range("需要 0 ≤ n ≤ 20");
  }
  long long product = 1;
  for (int i = 2; i <= n; ++i) {
    product *= i;
  }
  return product;
}

// 用阶乘公式计算小规模组合数。
long long combine(int n, int k) {
  if (k < 0 || k > n) {
    return 0;
  }
  return factorial(n) / (factorial(k) * factorial(n - k));
}

void test() {
  assert(combine(0, 0) == 1);
  assert(combine(5, 2) == 10);
  assert(combine(3, 4) == 0);
}

int main() {
  test();
  for (int k = 0; k <= 5; ++k) {
    std::cout << "C(5," << k << ") = " << combine(5, k) << '\n';
  }
}

/*
g++ -std=c++17 combine.cpp -o combine
./combine
C(5,0) = 1
C(5,1) = 5
C(5,2) = 10
C(5,3) = 10
C(5,4) = 5
C(5,5) = 1
*/
