/**
 * @desc
 * 浮点数近似相等c++语言示例
 */
#include <cassert>
#include <cmath>
#include <iostream>

// 用绝对误差容限比较两个有限浮点数。
bool approxEqual(double a, double b, double epsilon) {
  return std::abs(a - b) < epsilon;
}

void test() {
  assert(approxEqual(0.1 + 0.2, 0.3, 1e-10));
  assert(!approxEqual(0, 1, 1));
}

int main() {
  test();
  std::cout << "0.1 + 0.2 ≈ 0.3: " << std::boolalpha
        << approxEqual(0.1 + 0.2, 0.3, 1e-10) << '\n';
}

/*
g++ -std=c++17 approximate_equal.cpp -o approximate_equal
./approximate_equal
0.1 + 0.2 ≈ 0.3: true
*/
