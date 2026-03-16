#include <cmath>
#include <iostream>
#include <mutex>
#include <random>
#include <thread>
#include <vector>
int main() {
  char c = getchar();
  int s = -1;
  if ((c - 'A') <= ('Z' - 'A') && (c - 'A') >= 0)
    int s = c - 'A';
  else if ((c - 'a') <= ('z' - 'a') && (c - 'a') >= 0)
    int s = c - 'a';
  else
    std::cerr << "你不会看条件吗" << std::endl; // 你条件输出了吗？？？
  if (c >= 'a')
    c -= ('a' - 'A');
  // 6 4 2 0
  for (int j = 65; j <= c; ++j) {
    char p = j;
    int cha = c - p; // 便于计算空格
    for (int i = 1; i <= cha; ++i) {
      std::cout << "  ";
    }
    for (int i = 0; i <= j - 65; ++i) {
      if (i == j - 65) {
        std::cout << p;
        break; // 最后一次无空格
      }
      std::cout << p << "   ";
    }
    for (int i = 1; i <= cha; ++i) {
      std::cout << "  ";
    }
    std::cout << std::endl;
  }
  // 复制一遍，注意中间行去掉
  for (int j = c - 1; j >= 65; --j) {
    char p = j;
    int cha = c - p; // 便于计算空格
    for (int i = 1; i <= cha; ++i) {
      std::cout << "  ";
    }
    for (int i = 0; i <= j - 65; ++i) {
      if (i == j - 65) {
        std::cout << p;
        break; // 最后一次无空格
      }
      std::cout << p << "   ";
    }
    for (int i = 1; i <= cha; ++i) {
      std::cout << "  ";
    }
    std::cout << std::endl;
  }
  return 0;
}
