/**
 * @desc
 * 进制转换Java语言示例
 */
class BaseConversion {
  public static boolean validBase(int base) {
    return base == 2 || base == 8 || base == 10 || base == 16;
  }

  public static String convertBase(String num, int from, int to) {
    String digits = "0123456789ABCDEF";
    if (num.isEmpty() || !validBase(from) || !validBase(to)) {
      throw new IllegalArgumentException("数字或进制有误");
    }

    // 从左往右读，每次乘以进制数再加上当前位
    long value = 0;
    for (int i = 0; i < num.length(); i++) {
      int digit = digits.indexOf(Character.toUpperCase(num.charAt(i)));
      if (digit < 0 || digit >= from) {
        throw new IllegalArgumentException("数字超出进制范围");
      }
      if (value > (Long.MAX_VALUE - digit) / from) {
        throw new ArithmeticException("超出long范围");
      }
      value = value * from + digit;
    }

    // 除基取余，商继续参与下一次计算
    StringBuilder result = new StringBuilder();
    do {
      result.append(digits.charAt((int)(value % to)));
      value /= to;
    } while (value > 0);
    return result.reverse().toString();
  }

  public static void main(String args[]) {
    String num = "10011100";
    int[] bases = {10, 8, 16};
    for (int base : bases) {
      String result = convertBase(num, 2, base);
      String binary = convertBase(result, base, 2);
      System.out.println(num + " (2) = " + result + " (" + base + ") = " + binary + " (2)");
    }
  }
}

/*
javac BaseConversion.java
java BaseConversion
10011100 (2) = 156 (10) = 10011100 (2)
10011100 (2) = 234 (8) = 10011100 (2)
10011100 (2) = 9C (16) = 10011100 (2)
*/
