#!/usr/bin/env python3
# -*- coding: UTF-8 -*-
"""
@desc
进制转换python语言示例
10011100(2) = 156(10) = 234(8) = 9C(16)
"""

def convert_base(num, source, target):
  digits = '0123456789ABCDEF'
  if not num or source not in (2, 8, 10, 16) or target not in (2, 8, 10, 16):
    raise ValueError('数字或进制有误')

  # 从左往右，每读一位，将原数乘以进制数再加上当前位
  value = 0
  for item in num.upper():
    i = digits.find(item)
    if i < 0 or i >= source:
      raise ValueError('数字超出进制范围')
    value = value * source + i

  # 余数是最低位，商继续参与下一次计算
  result = []
  while value > 0:
    result.append(digits[value % target])
    value = value // target
  return ''.join(result[::-1]) if result else '0'

# test
if __name__ == '__main__':
  num = '10011100'
  for base in [10, 8, 16]:
    result = convert_base(num, 2, base)
    binary = convert_base(result, base, 2)
    print('%s (2) = %s (%d) = %s (2)' % (num, result, base, binary))

"""
python3 base_conversion.py
10011100 (2) = 156 (10) = 10011100 (2)
10011100 (2) = 234 (8) = 10011100 (2)
10011100 (2) = 9C (16) = 10011100 (2)
"""
