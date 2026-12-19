/**
 * @desc
 * 阶乘TypeScript语言示例
 */
function factorial(n: number): number {
  // 只演示结果在安全整数范围内的阶乘。
  if (!Number.isInteger(n) || n < 0 || n > 18) throw new RangeError('需要整数 0 ≤ n ≤ 18');
  let result = 1;
  for (let i = 2; i <= n; i++) result *= i;
  return result;
}

function test() {
  if (factorial(0) !== 1 || factorial(5) !== 120) throw new Error('阶乘计算错误');
}

function main() {
  test();
  for (let n = 0; n <= 5; n++) {
    const factors = Array.from({ length: n }, (_, i) => i + 1);
    console.log(n + '! = ' + factorial(n) + (n ? ' = ' + factors.join(' × ') : ''));
  }
}

main();

export { factorial };

/*
out=$(mktemp -d)
tsc --target es2020 --outDir "$out" --module commonjs Factorial.ts
node "$out/Factorial.js"
0! = 1
1! = 1 = 1
2! = 2 = 1 × 2
3! = 6 = 1 × 2 × 3
4! = 24 = 1 × 2 × 3 × 4
5! = 120 = 1 × 2 × 3 × 4 × 5
*/
