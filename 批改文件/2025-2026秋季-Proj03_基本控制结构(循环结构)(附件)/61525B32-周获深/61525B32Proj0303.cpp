
#include <cmath>
#include <iostream>
#include <mutex>
#include <random>
#include <thread> // 为什么包含那么多头文件呢？
#include <vector>
using namespace std;
int main() {
  int cnt = 0; // jishuqi
  int min1 = 0, min2 = 0, s = 0;
  do {
    cout << "Enter an integer<=0,use 1 to stop:";
    cin >> s;
    cout << endl;
    if (s <= min1) {
      min2 = min1, min1 = s;
    } else if (s < min2)
      min2 = s;
    if (s <= 0)
      cnt++;
  } while (s != 1);
  // 用了循环结构，选这个是因为先输入再判断
  if (cnt > 1)
    cout << cnt << " non-positive numbers were entered." << endl,
        cout << "The smallest number is " << min1 << endl,
        cout << "The second smallest number is " << min2 << endl;
  if (cnt == 1)
    cout << cnt << " non-positive number was entered." << endl,
        cout << "The smallest number is " << min1 << endl;
  if (cnt == 0)
    cout << "No non-positive numbers were entered." << endl;
}
