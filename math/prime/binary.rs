/**
 * @desc
 * 二进制与十进制转换rust语言示例
 */
fn to_binary(mut n: u64) -> String {
  let mut bits = Vec::new();
  // 余数按从低位到高位的顺序产生。
  loop {
    bits.push(if n % 2 == 0 { '0' } else { '1' });
    n /= 2;
    if n == 0 {
      break;
    }
  }
  bits.into_iter().rev().collect()
}

fn from_binary(bits: &str) -> Option<u64> {
  if bits.is_empty() {
    return None;
  }
  let mut value = 0u64;
  for bit in bits.chars() {
    let digit = match bit {
      '0' => 0,
      '1' => 1,
      _ => return None,
    };
    value = value.checked_mul(2)?.checked_add(digit)?;
  }
  Some(value)
}

fn test_binary() {
  assert_eq!(to_binary(0), "0");
  assert_eq!(to_binary(20), "10100");
  assert_eq!(from_binary("0010100"), Some(20));
  assert_eq!(from_binary("102"), None);
  assert_eq!(from_binary(&to_binary(u64::MAX)), Some(u64::MAX));
}

fn main() {
  test_binary();
  let bits = to_binary(20);
  println!("20 → {bits} → {}", from_binary(&bits).unwrap());
}

/*
rustc --edition 2021 binary.rs
./binary
20 → 10100 → 20
*/
