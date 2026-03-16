#include<iostream>
using namespace std;
int main() {
    int a, b, c;
    cout << "请输入三个整数" << endl;
    cin >> a >> b >> c;
    if (a == b && b == c && c == a)
    {
        cout << "三个数据都相等" << endl;

    }
    else if (a != b && b != c && c != a)
    {
        cout << "三个数据都不相等" << endl;

    }
    else
        cout << "三个数中两个数据相等的" << endl;      //? 按题意，应判断哪两个数相等
    return 0;

    
}
    
