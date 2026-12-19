#!/usr/bin/env python3
# -*- coding: UTF-8 -*-
"""
@desc
阶乘python语言示例
"""

def factorial(n: int) -> int:
  if n < 0:
    raise ValueError("需要非负整数")
  # 0! 是空积，保留初始值 1。
  result = 1
  for i in range(2, n + 1):
    result *= i
  return result


def test_factorial():
  assert factorial(0) == 1
  assert factorial(5) == 120


if __name__ == "__main__":
  test_factorial()
  for n in range(6):
    factors = " × ".join(str(i) for i in range(1, n + 1))
    print(f"{n}! = {factorial(n)}" + (f" = {factors}" if n else ""))

"""
python3 factorial.py
0! = 1
1! = 1 = 1
2! = 2 = 1 × 2
3! = 6 = 1 × 2 × 3
4! = 24 = 1 × 2 × 3 × 4
5! = 120 = 1 × 2 × 3 × 4 × 5
"""
