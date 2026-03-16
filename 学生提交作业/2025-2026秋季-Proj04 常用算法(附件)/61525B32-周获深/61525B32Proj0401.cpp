#include <cmath>
#include <fstream>
#include <iostream>
using namespace std;
bool check(int n) {
  int s = sqrt(n) + 1;
  for (int i = 2; i <= s; ++i) {
    if (!(n % i))
      return false;
  }
  return true;
}
bool icheck(int n) {
  int res = 0;
  // cout<<n<<"  yyy";
  while (n != 0) {
    res = res * 10 + (n % 10);
    n /= 10;
  }
  //   cout<<res<<" nnn "<<endl;
  return check(res);
}
int main() {
  ofstream outt("res.txt");
  for (int i = 1; i <= 1000; ++i) {
    if (check(i) && icheck(i)) {
      cout << i << endl;
      outt << i << endl;
    }
  }
  return 0;
}