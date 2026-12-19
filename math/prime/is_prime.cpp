/**
 * @desc
 * 质数判断c++语言示例
 */
#include <cassert>
#include <iostream>

bool isPrime(int n) {
  if (n < 2) {
    return false;
  }
  if (n % 2 == 0) {
    return n == 2;
  }
  // 排除偶数后，只需检查不超过平方根的奇数。
  for (int d = 3; d <= n / d; d += 2) {
    if (n % d == 0) {
      return false;
    }
  }
  return true;
}

void test() {
  assert(!isPrime(1) && !isPrime(25));
  assert(isPrime(2) && isPrime(47));
}

int main() {
  test();
  for (int n = 2; n <= 50; ++n) {
    if (isPrime(n)) {
      std::cout << n << ' ';
    }
  }
  std::cout << '\n';
}

/*
g++ -std=c++17 is_prime.cpp -o is_prime
./is_prime
2 3 5 7 11 13 17 19 23 29 31 37 41 43 47
*/
