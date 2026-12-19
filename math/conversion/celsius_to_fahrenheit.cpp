/**
 * @desc
 * 摄氏度与华氏度转换c++语言示例
 */
#include <cassert>
#include <iomanip>
#include <iostream>

// 使用浮点除法，避免换算系数被截断。
double celsiusToFahrenheit(double c) {
  return c * 9.0 / 5 + 32;
}

double fahrenheitToCelsius(double f) {
  return (f - 32) * 5.0 / 9;
}

void test() {
  assert(celsiusToFahrenheit(0) == 32);
  assert(fahrenheitToCelsius(212) == 100);
}

int main() {
  test();
  std::cout << std::fixed << std::setprecision(1);
  for (int c = 0; c <= 100; c += 5) {
    std::cout << c << " °C = " << celsiusToFahrenheit(c) << " °F\n";
  }
}

/*
g++ -std=c++17 celsius_to_fahrenheit.cpp -o celsius_to_fahrenheit
./celsius_to_fahrenheit
0 °C = 32.0 °F
5 °C = 41.0 °F
10 °C = 50.0 °F
15 °C = 59.0 °F
20 °C = 68.0 °F
25 °C = 77.0 °F
30 °C = 86.0 °F
35 °C = 95.0 °F
40 °C = 104.0 °F
45 °C = 113.0 °F
50 °C = 122.0 °F
55 °C = 131.0 °F
60 °C = 140.0 °F
65 °C = 149.0 °F
70 °C = 158.0 °F
75 °C = 167.0 °F
80 °C = 176.0 °F
85 °C = 185.0 °F
90 °C = 194.0 °F
95 °C = 203.0 °F
100 °C = 212.0 °F
*/
