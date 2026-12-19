/**
 * @desc
 * 芝诺二分法c++语言示例
 */
#include <cassert>
#include <iomanip>
#include <iostream>

// 芝诺二分法，每一步都走完剩余路程的一半。
double remainingDistance(double distance, int steps) {
  for (int i = 0; i < steps; ++i) distance /= 2;
  return distance;
}

void test() {
  assert(remainingDistance(1, 0) == 1);
  assert(remainingDistance(1, 3) == 0.125);
}

int main() {
  test();
  std::cout << std::fixed << std::setprecision(6);
  for (int i = 1; i <= 10; ++i) {
    std::cout << "第 " << i << " 步剩余 " << remainingDistance(1, i) << '\n';
  }
}

/*
g++ -std=c++17 zeno.cpp -o zeno
./zeno
第 1 步剩余 0.500000
第 2 步剩余 0.250000
第 3 步剩余 0.125000
第 4 步剩余 0.062500
第 5 步剩余 0.031250
第 6 步剩余 0.015625
第 7 步剩余 0.007812
第 8 步剩余 0.003906
第 9 步剩余 0.001953
第 10 步剩余 0.000977
*/
