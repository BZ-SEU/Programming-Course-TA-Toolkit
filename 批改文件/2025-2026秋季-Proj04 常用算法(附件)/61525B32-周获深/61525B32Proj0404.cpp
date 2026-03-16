#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;
int s[7], n;            //£¿£¿£¿£¿£¿£¿£¿È«¾ÖÁ¿
int a[1000001];
int cnt = 0;
void dfs(int k, int m, int beginn) {
  if (k == 0) {
    a[++cnt] = m;
    return;
  }
  for (int i = k; i >= 0; --i) {                    // ziyoudu geshu
    for (int j = beginn + 1; j <= n - i + 1; j++) { // kegaibianweishu
      if (s[j] != 0)
        dfs(k - 1, m - 1 * pow(10, n - j), beginn + 1);
      else
        dfs(k - 1, m + 9 * pow(10, n - j), beginn + 1);
      dfs(k - 1, m, beginn + 1);
      if (s[j] != 9)
        dfs(k - 1, m + 1 * pow(10, n - j), beginn + 1);
      else
        dfs(k - 1, m - 9 * pow(10, n - j), beginn + 1);
    }
  }
}
int main() {
  ifstream inc("data.txt");
  ofstream outc("password.txt");
  int m, k;
  inc >> n >> m >> k;
  int mm = m;
  for (int i = 1; i <= n; ++i) {
    s[n - i + 1] = m % 10;
    m /= 10;
  }
  // for(int i=1;i<=n;++i)cout<<s[i]<<endl;
  dfs(k, mm, 0);
  sort(a + 1, a + 1 + cnt);
  int *last = unique(a + 1, a + cnt + 1);
  for (int *i = a + 1; i != last; ++i) {
    outc << *i << endl;
  }
  return 0;
}
