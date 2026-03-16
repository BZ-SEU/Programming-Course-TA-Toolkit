#include <iostream>
using namespace std;

int main()
{
    int n;
    cout << "Input n(n<50):";
    cin >> n;
    long long sum = 0;
    long long t = 1; // 用long long防止溢出
    cout << "sum = ";
    for (int i = 1; i <= n; ++i)
    {
        t = t * i; // 利用上一次的阶乘结果，避免重复计算
        sum = sum + t;
        if (i < n)
            cout << i << "! + ";
        else
            cout << i << "! ";
    }
    cout << "= " << sum << endl;
    return 0;
}