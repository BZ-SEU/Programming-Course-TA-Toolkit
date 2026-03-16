#include <cmath>
#include <fstream>
#include <iostream>
using namespace std;
int cnt = 0;
int a, b, c, d;
void findd(int a, int b, int c, int l, int r) {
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
  for (a = 2; a <= 3; ++a) {
    int x = 3.0 / (double)(1.0 - (double)(1.0 / a));
    for (b = a; b <= x; ++b) {
      for (c = b; c <= (int)((double)(2.0) /
                             (double)((double)1.0 - (double)1.0 / (double)a -
                                      (double)1.0 / (double)b));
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