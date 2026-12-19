/**
 * @desc
 * 二进制与十进制转换TypeScript语言示例
 */
function toBinary(n: number): string {
  if (!Number.isSafeInteger(n) || n < 0) throw new RangeError('需要非负安全整数');
  const bits = [];
  // 除 2 取余先得到低位，输出前反转。
  do {
    bits.push(n % 2);
    n = Math.floor(n / 2);
  } while (n > 0);
  return bits.reverse().join('');
}

function fromBinary(bits: string): number {
  if (!/^[01]+$/.test(bits)) throw new Error('非法二进制串');
  let value = 0;
  for (const bit of bits) value = value * 2 + (bit === '1' ? 1 : 0);
  if (!Number.isSafeInteger(value)) throw new RangeError('超出安全整数范围');
  return value;
}

function test() {
  if (toBinary(0) !== '0' || toBinary(20) !== '10100' || fromBinary('0010100') !== 20) {
    throw new Error('二进制转换错误');
  }
}

function main() {
  test();
  const bits = toBinary(20);
  console.log('20 →', bits, '→', fromBinary(bits));
}

main();

export { toBinary, fromBinary };

/*
out=$(mktemp -d)
tsc --target es2020 --outDir "$out" --module commonjs Binary.ts
node "$out/Binary.js"
20 → 10100 → 20
*/
