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
  // 合数至少有一个因子不大于其平方根。
  for (int d = 2; d <= n / d; ++d) {
    if (n % d == 0) {
      return false;
    }
  }
  return true;
}

void test() {
  assert(!isPrime(1) && !isPrime(49));
  assert(isPrime(2) && isPrime(17));
}

int main() {
  test();
  std::cout << "17 是质数吗？" << std::boolalpha << isPrime(17) << '\n';
}

/*
g++ -std=c++17 prime.cpp -o prime
./prime
17 是质数吗？true
*/
