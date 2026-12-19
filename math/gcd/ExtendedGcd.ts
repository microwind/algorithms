/**
 * @desc
 * 扩展欧几里得算法TypeScript语言示例
 */
function extendedGcd(a: number, b: number): [number, number, number] {
  if (!Number.isSafeInteger(a) || !Number.isSafeInteger(b) || a < 0 || b < 0) {
    throw new RangeError('需要非负安全整数');
  }
  if (b === 0) return [a, 1, 0];
  const [g, x, y] = extendedGcd(b, a % b);
  // 用 a - floor(a/b) × b 替换余数，得到原来两个数的系数。
  return [g, y, x - Math.floor(a / b) * y];
}

function modInverse(a: number, m: number): number | null {
  if (m <= 1) return null;
  const [g, x] = extendedGcd(a, m);
  if (g !== 1) return null;
  return x < 0 ? x + m : x;
}

function test() {
  const [g, x, y] = extendedGcd(240, 46);
  if (g !== 2 || 240 * x + 46 * y !== g || modInverse(3, 11) !== 4 || modInverse(6, 9) !== null) {
    throw new Error('扩展欧几里得计算错误');
  }
}

function main() {
  test();
  const [g, x, y] = extendedGcd(240, 46);
  console.log('240 ×', x, '+ 46 ×', y, '=', g);
  console.log('3 在模 11 下的逆元 =', modInverse(3, 11));
}

main();

export { extendedGcd, modInverse };

/*
out=$(mktemp -d)
tsc --target es2020 --outDir "$out" --module commonjs ExtendedGcd.ts
node "$out/ExtendedGcd.js"
240 × -9 + 46 × 47 = 2
3 在模 11 下的逆元 = 4
*/
