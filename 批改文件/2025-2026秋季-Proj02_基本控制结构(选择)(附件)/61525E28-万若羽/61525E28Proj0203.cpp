#include <iostream>
using namespace std;
int main() {
    int num1, num2, result;
    char x;
    cin >> num1 >> x >> num2;
    if (x == '+') {
        result = num1 + num2;
    }
    else if (x == '-') {
        result = num1 - num2;
    }
    else if (x == '*') {
        result = num1 * num2;
    }
    else if (x == '/') {
        if (num2 == 0) {
            cout << "除数不能为0!" << endl;
            return 0;
        }
        result = num1 / num2;
    }
    else {
        cout << "无效的运算符!" << endl;
        return 0;
    }
    // 输出时给负数加括号
    if (num1 < 0) {
        cout << "(" << num1 << ")";
    }
    else {
        cout << num1;
    }
    cout << " " << x << " ";
    if (num2 < 0) {
        cout << "(" << num2 << ")";
    }
    else {
        cout << num2;
    }
    cout << " = ";
    if (result < 0) {
        cout << "(" << result << ")";
    }
    else {
        cout << result;
    }
    cout << endl;
    return 0;
}


