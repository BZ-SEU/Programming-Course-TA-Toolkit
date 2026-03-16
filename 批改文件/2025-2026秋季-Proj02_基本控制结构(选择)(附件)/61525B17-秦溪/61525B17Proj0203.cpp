//简单整数运算
#include<iostream>
#include<cmath>
using namespace std;

int main() {
	int a, b;
	char ys;
	cout << "请输入算术表达式：";
	cin >> a >> ys >> b;
	switch(ys){
    case '+':
        cout << a << " + " << b << " = " << a + b << endl;      //? 负数输出呢？
        break;
    case '-':
        // 处理“- -b”这类情况，输出为“- (-b) ”
        if (b < 0) {
            cout << a << " - (" << b << ") = " << a - b << endl;
        }
        else {
            cout << a << " - " << b << " = " << a - b << endl;
        }
        break;
    case '*':
        // 处理负数乘法，如“-a * b”输出为“(-a) * b”
        if (a < 0 && b < 0) {
            cout << "(" << a << ") * (" << b << ") = " << (a * b) << endl;
        }
        else if (a < 0) {
            cout << "(" << a << ") * " << b << " = " << (a * b) << endl;
        }
        else if (b < 0) {
            cout << a << " * (" << b << ") = " << (a * b) << endl;
        }
        else {
            cout << a << " * " << b << " = " << a * b << endl;
        }
        break;
    case '/':
        if (b == 0) {
            cout << "除数不能为0！" << endl;
        }
        else {
            // 处理负数除法，如“-50 / 3”输出为“(-50)/3 = (-16)”
            if (a < 0 && b < 0) {
                cout << "(" << a << ")/(" << b << ") = " << (a / b) << endl;
            }
            else if (a < 0) {
                cout << "(" << a << ")/" << b << " = " << (a / b) << endl;
            }
            else if (b < 0) {
                cout << a << "/(" << b << ") = " << (a / b) << endl;
            }
            else {
                cout << a << "/" << b << " = " << a / b << endl;
            }
        }
        break;
    }
}