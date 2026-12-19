/**
 * @desc
 * 进制转换rust语言示例
 */
fn convert_base(num: &str, from: u64, to: u64) -> Option<String> {
  let digits = b"0123456789ABCDEF";
  if num.is_empty() || ![2, 8, 10, 16].contains(&from) || ![2, 8, 10, 16].contains(&to) {
    return None;
  }

  // 每读一位，将原数乘以进制数，再加上当前位
  let mut value = 0u64;
  for item in num.bytes() {
    let digit = digits.iter().position(|&c| c == item.to_ascii_uppercase())? as u64;
    if digit >= from || value > (u64::MAX - digit) / from {
      return None;
    }
    value = value * from + digit;
  }

  // 余数从低位到高位排列，最后倒序输出
  let mut result: Vec<char> = Vec::new();
  loop {
    result.push(digits[(value % to) as usize] as char);
    value /= to;
    if value == 0 {
      break;
    }
  }
  return Some(result.iter().rev().collect());
}

fn main() {
  let num = "10011100";
  for base in [10, 8, 16] {
    let result = convert_base(num, 2, base).unwrap();
    let binary = convert_base(&result, base, 2).unwrap();
    println!("{} (2) = {} ({}) = {} (2)", num, result, base, binary);
  }
}

/*
rustc base_conversion.rs
./base_conversion
10011100 (2) = 156 (10) = 10011100 (2)
10011100 (2) = 234 (8) = 10011100 (2)
10011100 (2) = 9C (16) = 10011100 (2)
*/
