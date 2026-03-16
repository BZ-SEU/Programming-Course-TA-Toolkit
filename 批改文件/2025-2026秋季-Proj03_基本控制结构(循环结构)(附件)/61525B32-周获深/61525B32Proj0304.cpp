#include <cmath>
#include <iostream>
#include <mutex>
#include <random>
#include <thread>
#include <vector>
#include <numeric>
int main() {
  long long ans1 = 0, ans2 =1;
  long long a, b, c;
  a = 1, b = 1, c = 2;
  int cnt=0;
  for (int i = 1; ; ++i) {
    long long LCM=std::lcm(ans2,b);
    long long fenzi=(LCM/b)*c+(LCM/ans2)*ans1;
    long long yinshu=std::gcd(fenzi,LCM);
    ans1=fenzi/yinshu;
    ans2=LCM/yinshu;
    std::cout << ans1<<"/"<<ans2<<"    ";
    cnt++;if(!(cnt%2))std::cout<<std::endl;
    if(cnt==18)break;
    a = b + c; // 3
    LCM=std::lcm(ans2,c);
    fenzi=(LCM/c)*a+(LCM/ans2)*ans1;
    yinshu=std::gcd(fenzi,LCM);
    ans1=fenzi/yinshu;
    ans2=LCM/yinshu;
    std::cout << ans1<<"/"<<ans2<<"    ";
    cnt++;if(!(cnt%2))std::cout<<std::endl;
    if(cnt==18)break;
    b = a + c; // 5
    LCM=std::lcm(ans2,a);
    fenzi=(LCM/a)*b+(LCM/ans2)*ans1;
    yinshu=std::gcd(fenzi,LCM);
    ans1=fenzi/yinshu;
    ans2=LCM/yinshu;
    std::cout << ans1<<"/"<<ans2<<"    ";
    cnt++;if(!(cnt%2))std::cout<<std::endl;
    if(cnt==18)break;
    c = a + b;// 8
    // 一个无记忆的递推吧，多用一个变量来传递数据
  }
  return 0;
}
