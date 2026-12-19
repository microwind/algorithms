/**
 * @desc
 * 杨辉三角与组合数c++语言示例
 */
#include <algorithm>
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

long long combinationDP(int n, int k) {
  if (k < 0 || k > n) {
    return 0;
  }
  if (n > 66) {
    throw std::out_of_range("示例范围 n ≤ 66");
  }
  k = std::min(k, n - k);
  std::vector<long long> row(k + 1);
  row[0] = 1;
  for (int i = 1; i <= n; ++i) {
    // 从右向左更新，保证左侧仍是上一行的值。
    for (int j = std::min(i, k); j > 0; --j) row[j] += row[j - 1];
  }
  return row[k];
}

void test() {
  assert(combinationDP(0, 0) == 1);
  assert(combinationDP(10, 3) == 120);
  assert(combinationDP(5, 6) == 0);
}

int main() {
  test();
  for (int n = 0; n < 7; ++n) {
    for (int k = 0; k <= n; ++k) {
      std::cout << combinationDP(n, k) << ' ';
    }
    std::cout << '\n';
  }
}

/*
g++ -std=c++17 combination.cpp -o combination
./combination
1
1 1
1 2 1
1 3 3 1
1 4 6 4 1
1 5 10 10 5 1
1 6 15 20 15 6 1
*/
