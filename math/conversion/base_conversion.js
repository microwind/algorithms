/**
 * @desc
 * 进制转换JS语言示例
 * 10011100(2) = 156(10) = 234(8) = 9C(16)
 */
;(function () {
  function convertBase(num, from, to) {
    const digits = '0123456789ABCDEF'
    const bases = [2, 8, 10, 16]
    if (!num || !bases.includes(from) || !bases.includes(to)) {
      throw new Error('数字或进制有误')
    }

    // 从左往右逐位累加，如二进制101，即(1 * 2 + 0) * 2 + 1
    let value = 0n
    for (let i = 0; i < num.length; i++) {
      const digit = digits.indexOf(num[i].toUpperCase())
      if (digit < 0 || digit >= from) {
        throw new Error('数字超出进制范围')
      }
      value = value * BigInt(from) + BigInt(digit)
    }

    // 先得到低位，最后将余数倒序排列
    const result = []
    do {
      result.push(digits[Number(value % BigInt(to))])
      value /= BigInt(to)
    } while (value > 0n)
    return result.reverse().join('')
  }

  /* test */
  const num = '10011100'
  for (const base of [10, 8, 16]) {
    const result = convertBase(num, 2, base)
    const binary = convertBase(result, base, 2)
    console.log(num + ' (2) = ' + result + ' (' + base + ') = ' + binary + ' (2)')
  }
})()

/*
node base_conversion.js
10011100 (2) = 156 (10) = 10011100 (2)
10011100 (2) = 234 (8) = 10011100 (2)
10011100 (2) = 9C (16) = 10011100 (2)
*/
