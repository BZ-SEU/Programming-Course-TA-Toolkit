#include <bits/stdc++.h>
using namespace std;
double a[6], ans;

int main()
{
    cout << "Please input your grade:";
    for (int i = 1; i <= 5; ++i)
    {
        scanf("%lf", &a[i]);
        ans += a[i];
    }
    cout << ans / 5 << endl;
    return 0;
}