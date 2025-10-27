#include <bits/stdc++.h>
using namespace std;
double r, a, v, m;
#define pi 3.14
int main()
{
    cout << "Please input radius："; // 这是中文冒号，为什么要中英混杂？
    cin >> r;
    a = pi * 4 * r * r;
    v = a * r / 3;
    m = v * 7.8;
    cout << "Radius r：";
    cout << r;
    cout << endl
         << "Ball serface area:";
    cout << a;
    cout << endl
         << "Ball volumn:";
    cout << v;
    cout << endl
         << "Ball mass:";
    cout << m << endl;
    return 0;
}