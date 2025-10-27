#include <bits/stdc++.h>
using namespace std;
double a[6], ans;

int main()
{
    cout << "Please input your grade:";
    for (int i = 1; i <= 5; ++i)
    {
        scanf("%lf", &a[i]); // 尽量不要用c语言的写法除非你学不会c++
        ans += a[i];
    }
    cout << ans / 5 << endl;
    return 0;
}