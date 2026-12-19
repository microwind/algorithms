/**
 * @desc
 * 杨辉三角与组合数TypeScript语言示例
 */
function combinationDP(n: number, k: number): number {
  if (!Number.isInteger(n) || !Number.isInteger(k) || n < 0 || n > 56) {
    throw new RangeError('需要整数参数且 0 ≤ n ≤ 56');
  }
  if (k < 0 || k > n) return 0;
  k = Math.min(k, n - k);
  const row = new Array(k + 1).fill(0);
  row[0] = 1;
  for (let i = 1; i <= n; i++) {
    // 从右向左更新，避免覆盖上一行的左邻项。
    for (let j = Math.min(i, k); j > 0; j--) row[j] += row[j - 1];
  }
  return row[k];
}

function test() {
  if (combinationDP(0, 0) !== 1 || combinationDP(10, 3) !== 120 || combinationDP(5, 6) !== 0) {
    throw new Error('组合数计算错误');
  }
}

function main() {
  test();
  for (let n = 0; n < 7; n++) {
    const row = Array.from({ length: n + 1 }, (_, k) => combinationDP(n, k));
    console.log(row.join(' '));
  }
}

main();

export { combinationDP };

/*
out=$(mktemp -d)
tsc --target es2020 --outDir "$out" --module commonjs Combination.ts
node "$out/Combination.js"
1
1 1
1 2 1
1 3 3 1
1 4 6 4 1
1 5 10 10 5 1
1 6 15 20 15 6 1
*/
