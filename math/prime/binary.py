#!/usr/bin/env python3
# -*- coding: UTF-8 -*-
"""
@desc
二进制与十进制转换python语言示例
"""

def to_binary(n: int) -> str:
  if n < 0:
    raise ValueError("需要非负整数")
  if n == 0:
    return "0"
  # 余数按从低位到高位的顺序产生。
  bits = []
  while n:
    bits.append("01"[n % 2])
    n //= 2
  return "".join(reversed(bits))


def from_binary(bits: str) -> int:
  if not bits or any(bit not in "01" for bit in bits):
    raise ValueError("非法二进制串")
  value = 0
  for bit in bits:
    value = value * 2 + (1 if bit == "1" else 0)
  return value


def test_binary():
  assert to_binary(0) == "0"
  assert to_binary(20) == "10100"
  assert from_binary("0010100") == 20


if __name__ == "__main__":
  test_binary()
  bits = to_binary(20)
  print(f"20 → {bits} → {from_binary(bits)}")

"""
python3 binary.py
20 → 10100 → 20
"""
