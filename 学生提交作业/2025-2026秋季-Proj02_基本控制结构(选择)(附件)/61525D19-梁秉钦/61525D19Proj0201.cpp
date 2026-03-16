#include<iostream>
using namespace std;
int main() {
    int a, b, c;
    cout << "请输入三个数" << endl;
    cin >> a >> b >> c;
    if (a == b and b == c) {
        cout << "三个数相等" << endl;
    }
    else if (a == b and b != c) {
        cout << "第一二个数相等" << endl;
    }
    else if (a != b and b == c) {
        cout << "第二三个数相等" << endl;
    }
    else if (a != b and a == c) { // 写错了，导致结果出错
        cout << "第一三个数相等" << endl;
    }
    else {
        cout << "三个数都不相等" << endl;
    }
    return 0;
}