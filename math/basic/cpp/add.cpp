/**
 * @desc
 * 加法c++语言示例
 */
#include <cassert>
#include <climits>
#include <iostream>

long long add(int a, int b) {
  // 在相加之前提升类型，保留超出 32 位的结果。
  return static_cast<long long>(a) + b;
}

void test() {
  assert(add(-3, 3) == 0);
  assert(add(INT_MAX, 1) > INT_MAX);
}

int main() {
  test();
  std::cout << "5 + 3 = " << add(5, 3) << '\n';
}

/*
g++ -std=c++17 add.cpp -o add
./add
5 + 3 = 8
*/
