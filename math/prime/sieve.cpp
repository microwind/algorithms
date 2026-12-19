/**
 * @desc
 * 埃拉托斯特尼筛法c++语言示例
 */
#include <cassert>
#include <iostream>
#include <vector>

std::vector<int> sieve(int n) {
  if (n < 2) {
    return {};
  }
  std::vector<bool> composite(static_cast<std::size_t>(n) + 1);
  std::vector<int> primes;
  for (long long p = 2; p <= n; ++p) {
    if (composite[p]) continue;
    primes.push_back(static_cast<int>(p));
    // 小于 p² 的倍数已由更小的质因数筛掉。
    for (long long j = p * p; j <= n; j += p) composite[j] = true;
  }
  return primes;
}

void test() {
  assert(sieve(1).empty());
  assert(sieve(10) == std::vector<int>({2, 3, 5, 7}));
  assert(sieve(100).size() == 25);
}

int main() {
  test();
  for (int p : sieve(100)) {
    std::cout << p << ' ';
  }
  std::cout << '\n';
}

/*
g++ -std=c++17 sieve.cpp -o sieve
./sieve
2 3 5 7 11 13 17 19 23 29 31 37 41 43 47 53 59 61 67 71 73 79 83 89 97
*/
