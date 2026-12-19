/**
 * @desc
 * 判断完全数c++语言示例
 */
#include <cassert>
#include <iostream>

bool isPerfect(int n) {
  if (n < 2) {
    return false;
  }
  long long sum = 1;
  for (int d = 2; d <= n / d; ++d) {
    if (n % d != 0) continue;
    // 真因数成对出现，完全平方数的平方根只加一次。
    sum += d;
    if (d != n / d) {
      sum += n / d;
    }
  }
  return sum == n;
}

void test() {
  assert(!isPerfect(1) && !isPerfect(36));
  assert(isPerfect(6) && isPerfect(28) && isPerfect(496));
}

int main() {
  test();
  std::cout << "1000 以内的完全数";
  for (int n = 2; n <= 1000; ++n) {
    if (isPerfect(n)) {
      std::cout << ' ' << n;
    }
  }
  std::cout << '\n';
}

/*
g++ -std=c++17 is_perfect.cpp -o is_perfect
./is_perfect
1000 以内的完全数 6 28 496
*/
