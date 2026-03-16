#include <cmath>
#include <fstream>
#include <iostream>
using namespace std;
int cnt = 0;            //! 不应定义全局量
double x[3];
int a, b, c, d;         //！ 应为double类型
double f(double x) { return a * x * x * x + b * x * x + c * x + d; }
void findd(double l, double r) {
  //   cout<<"l,r:"<<l<<" "<<r<<endl;
  if (f(l) * f(r) > 0)
    return;
  if (abs(f(l)) < 1e-6) {
    //  cout<<"666"<<endl;
    x[cnt++] = l;
    return;
  }
  if (r <= l + 1e-6) {
    x[cnt++] = r;
    return;
  }
  double mid = (l + r) / 2;
  findd(l, mid);        //?  递归。根据mid与l，r比较结果，不同的调用更好
  findd(mid, r);
  return;
}

int main() {
  cout << "shuru:";
  cin >> a >> b >> c >> d;
  for (int i = -10; i < 10; ++i) {  //？ 根据题意，i定义double类型更好
    if (f(i) * f(i + 1) < 0)
      findd(i, (i + 1));
    if (f(i) == 0)
      x[cnt++] = i;
  }
  if (f(10) == 0)       //？ 经过计算的实数相等比较，可能有误差，导致运行错误
    x[cnt++] = 10;
  for (int i = 0; i < cnt; ++i)
    cout << x[i] << "  ";
  return 0;
}
// a   端点单独判断
// b   是的遍历+二分//还可以直接*100000,复杂度O（1000000）      //？ 这样的枚举相当于随机搜索了，效率太低了，这类主要是希望可以利用数学原理
