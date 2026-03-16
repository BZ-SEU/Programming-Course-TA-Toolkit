#include <cmath>
#include <fstream>
#include <iostream>
using namespace std;
int cnt = 0;
int a, b, c, d;
void findd(int a, int b, int c, int l, int r) {     //？ s，利用分数计算可得，直接使用数学模型验证即可
  if (l + 1 >= r) {
    if (abs((double)1.0 / a + (double)1.0 / b + (double)1.0 / c +
            (double)1.0 / r - 1) < 1e-6) {
      cout << "Solution:(" << a << "," << b << "," << c << "," << r << ")"
           << endl;
      ++cnt;
    }
    return;
  }
  int mid = (l + r) >> 1;
  findd(a, b, c, l, mid);
  findd(a, b, c, mid, r);
}
int main() {
  //  cout<<"shuru:";
  //   cin>>a>>b>>c>>d;
  for (a = 2; a <= 3; ++a) {        //? 变量命名与题目中的数学公式符合一致更聚可读性，p的枚举范围错误
    int x = 3.0 / (double)(1.0 - (double)(1.0 / a));        //？ q枚举范围有误差
    for (b = a; b <= x; ++b) {
      for (c = b; c <= (int)((double)(2.0) /
                             (double)((double)1.0 - (double)1.0 / (double)a -
                                      (double)1.0 / (double)b));    //？ r枚举范围有误差
           ++c) {
        findd(
            a, b, c, c,
            5000); //(int)((double)(1.0)/(double)((double)1.0-(double)1.0/(double)a-(double)1.0/(double)b-(double)1.0/(double)c)));
      }
    }
  }
  cout << cnt << "  Integer solution." << endl;
  return 0;
}
// 正确性:1e-6<<1/5000，d小于5000,因为此时已经凑不到1了