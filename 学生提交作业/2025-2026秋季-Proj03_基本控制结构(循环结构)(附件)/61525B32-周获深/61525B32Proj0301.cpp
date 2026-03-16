#include <cmath>
#include <iostream>
#include <mutex>
#include <random>
#include <thread>
#include <vector>
int main() {
  long double ans = 0;
  double a, b, c;
  a = 1, b = 1, c = 2;
  for (int i = 1; i <= 6; ++i) {
    ans += c / b;
    std::cout << ans << "    ";
    a = b + c; // 3
    ans += a / c;
    std::cout << ans << "    ";
    b = a + c; // 5
    ans += b / a;
    std::cout << ans << "    ";
    c = a + b; // 8
    if (!(i % 2))
      std::cout << std::endl;
    // 一个无记忆的递推吧，多用一个变量来传递数据
  }
  return 0;
}
