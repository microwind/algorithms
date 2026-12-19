/**
 * @desc
 * 最大值与最小值c++语言示例
 */
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

std::pair<int, int> minMax(const std::vector<int>& numbers) {
  if (numbers.empty()) {
    throw std::invalid_argument("空序列没有最值");
  }

  // 从首元素开始，全部为负数时也能正确找到最大值。
  int low = numbers.front(), high = low;
  for (int n : numbers) {
    if (n < low) {
      low = n;
    }
    if (n > high) {
      high = n;
    }
  }
  return {low, high};
}

void test() {
  assert(minMax({-5, -2, -8}) == std::make_pair(-8, -2));
  assert(minMax({3}) == std::make_pair(3, 3));
}

int main() {
  test();
  auto [low, high] = minMax({5, 3, 9, 1});
  std::cout << "最小值 = " << low << "，最大值 = " << high << '\n';
}

/*
g++ -std=c++17 max.cpp -o max
./max
最小值 = 1，最大值 = 9
*/
