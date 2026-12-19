/**
 * @desc
 * 阶乘rust语言示例
 */
fn factorial(n: u32) -> u64 {
  assert!(n <= 20, "21! 超出 u64 的表示范围");
  // 空区间的积为 1，因此 0! 也能直接计算。
  (1..=u64::from(n)).product()
}

fn test_factorial() {
  assert_eq!(factorial(0), 1);
  assert_eq!(factorial(5), 120);
}

fn main() {
  test_factorial();
  for n in 0..=5 {
    print!("{n}! = {}", factorial(n));
    if n > 0 {
      print!(" = 1");
    }
    for i in 2..=n {
      print!(" × {i}");
    }
    println!();
  }
}

/*
rustc --edition 2021 factorial.rs
./factorial
0! = 1
1! = 1 = 1
2! = 2 = 1 × 2
3! = 6 = 1 × 2 × 3
4! = 24 = 1 × 2 × 3 × 4
5! = 120 = 1 × 2 × 3 × 4 × 5
*/
