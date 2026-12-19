/**
 * @desc
 * 判断偶数c++语言示例
 */
#include <cassert>
#include <iostream>

// 负偶数除以 2 的余数也为零。
bool isEven(int n) {
  return n % 2 == 0;
}

void test() {
  assert(isEven(0) && isEven(-4));
  assert(!isEven(-3));
}

int main() {
  test();
  for (int i = 1; i <= 10; ++i) {
    std::cout << i << (isEven(i) ? " 是偶数" : " 是奇数") << '\n';
  }
}

/*
g++ -std=c++17 is_even.cpp -o is_even
./is_even
1 是奇数
2 是偶数
3 是奇数
4 是偶数
5 是奇数
6 是偶数
7 是奇数
8 是偶数
9 是奇数
10 是偶数
*/
