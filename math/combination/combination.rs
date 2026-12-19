/**
 * @desc
 * 杨辉三角与组合数rust语言示例
 */
fn combination_dp(n: usize, k: usize) -> i64 {
  if k > n {
    return 0;
  }
  assert!(n <= 66, "示例范围 n ≤ 66");
  let k = k.min(n - k);
  let mut row = vec![0; k + 1];
  row[0] = 1;
  for i in 1..=n {
    // 从右向左更新，避免覆盖上一行的左邻项。
    for j in (1..=i.min(k)).rev() {
      row[j] += row[j - 1];
    }
  }
  row[k]
}

fn test_combination() {
  assert_eq!(combination_dp(0, 0), 1);
  assert_eq!(combination_dp(10, 3), 120);
  assert_eq!(combination_dp(5, 6), 0);
}

fn main() {
  test_combination();
  for n in 0..7 {
    for k in 0..=n {
      print!("{} ", combination_dp(n, k));
    }
    println!();
  }
}

/*
rustc --edition 2021 combination.rs
./combination
1
1 1
1 2 1
1 3 3 1
1 4 6 4 1
1 5 10 10 5 1
1 6 15 20 15 6 1
*/
