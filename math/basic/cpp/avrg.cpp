/**
 * @desc
 * 平均值c++语言示例
 */
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

double average(const std::vector<int>& numbers) {
  if (numbers.empty()) {
    throw std::invalid_argument("空序列没有平均值");
  }

  // 用浮点数累加，除法时保留小数部分。
  double sum = 0;
  for (int n : numbers) {
    sum += n;
  }
  return sum / numbers.size();
}

void test() {
  assert(average({1, 2}) == 1.5);
  assert(average({-3, 3}) == 0);
}

int main() {
  test();
  std::cout << "平均值 = " << average({10, 20, 30, 40}) << '\n';
}

/*
g++ -std=c++17 avrg.cpp -o avrg
./avrg
平均值 = 25
*/
