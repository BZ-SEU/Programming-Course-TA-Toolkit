#include<iostream>
#include<string>

using namespace std;
int main() {
    int a, b, s;
    char op;
    cout << "请输入算式：";
    cin >> a >> op >> b;  //输入
    if (op == '/' && b == 0) {
        cout << "除数不能为0！" << endl;
        return 0;
    }
    if (a < 0) {
        cout << "(" << a << ")";
    }
    else {
        cout << a;
    }
    cout << " " << op << " ";
    if (b < 0) {
        cout << "(" << b << ")";
    }
    else {
        cout << b;
    }                            //加上该加的括号

    cout << " = ";

    s = 0;
    switch (op) {      //运算
        case '+':
            s = a + b;
            break;
        case '-':
            s = a - b;
            break;
        case '*':
            s = a * b;
            break;
        case '/':
            s = a / b;
            break;
        default:
            cout << "无效的运算符！" << endl;
    }

    if (s < 0) {
        cout << "(" << s << ")" << endl;  //括号
    }
    else {
        cout << s << endl;
    }
    return 0;

}
		