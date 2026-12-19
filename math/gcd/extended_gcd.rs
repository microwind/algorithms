/**
 * @desc
 * 扩展欧几里得算法rust语言示例
 */
// 返回 g, x, y，满足 ax + by = g。
fn extended_gcd(a: i64, b: i64) -> (i64, i64, i64) {
  assert!(a >= 0 && b >= 0, "需要非负整数");
  if b == 0 {
    return (a, 1, 0);
  }
  let (g, x, y) = extended_gcd(b, a % b);
  (g, y, x - (a / b) * y)
}

fn mod_inverse(a: i64, m: i64) -> Option<i64> {
  if m <= 1 {
    return None;
  }
  let (g, x, _) = extended_gcd(a, m);
  (g == 1).then(|| x.rem_euclid(m))
}

fn test_extended_gcd() {
  let (g, x, y) = extended_gcd(240, 46);
  assert_eq!(g, 2);
  assert_eq!(240 * x + 46 * y, g);
  assert_eq!(mod_inverse(3, 11), Some(4));
  assert_eq!(mod_inverse(6, 9), None);
}

fn main() {
  test_extended_gcd();
  let (g, x, y) = extended_gcd(240, 46);
  println!("240 × {x} + 46 × {y} = {g}");
  println!("3 在模 11 下的逆元 = {}", mod_inverse(3, 11).unwrap());
}

/*
rustc --edition 2021 extended_gcd.rs
./extended_gcd
240 × -9 + 46 × 47 = 2
3 在模 11 下的逆元 = 4
*/
