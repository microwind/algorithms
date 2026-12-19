/**
 * @desc
 * 进制转换TypeScript语言示例
 */
class BaseConversion {
  num: string;
  from: number;

  constructor(num: string, from: number) {
    this.num = num;
    this.from = from;
  }

  convert(to: number): string {
    const digits = "0123456789ABCDEF";
    const bases = [2, 8, 10, 16];
    if (!this.num || !bases.includes(this.from) || !bases.includes(to)) {
      throw new Error("数字或进制有误");
    }

    // 将原数乘以进制数，再加上当前位
    let value = 0n;
    for (let i = 0; i < this.num.length; i++) {
      const digit = digits.indexOf(this.num[i].toUpperCase());
      if (digit < 0 || digit >= this.from) {
        throw new Error("数字超出进制范围");
      }
      value = value * BigInt(this.from) + BigInt(digit);
    }

    // 除以目标进制数，余数从低位到高位排列
    const result: Array<string> = [];
    do {
      result.push(digits[Number(value % BigInt(to))]);
      value /= BigInt(to);
    } while (value > 0n);
    return result.reverse().join("");
  }
}

// test
const num = "10011100";
const conversion = new BaseConversion(num, 2);
for (const base of [10, 8, 16]) {
  const result = conversion.convert(base);
  const binary = new BaseConversion(result, base).convert(2);
  console.log(num + " (2) = " + result + " (" + base + ") = " + binary + " (2)");
}

/*
out=$(mktemp -d)
tsc --target es2020 --outDir "$out" BaseConversion.ts
node "$out/BaseConversion.js"
10011100 (2) = 156 (10) = 10011100 (2)
10011100 (2) = 234 (8) = 10011100 (2)
10011100 (2) = 9C (16) = 10011100 (2)
*/
