//简单计算器
#include <iostream>
using namespace std;

int main() {
    // 定义变量存储两个操作数和运算符
    int num1, num2;
    char op;

    cout << "请输入表达式（格式：操作数1 运算符 操作数2）：";
    cin >> num1 >> op >> num2;

    // 根据运算符进行相应的计算
    switch (op) {
    case '+': {
        //实现负数输出增添括号
        if (num1 < 0) {
            cout << "(" << num1 << ")";
        }
        else {
            cout << num1;
        }
        cout << " + ";
        if (num2 < 0) {
            cout << "(" << num2 << ")";
        }
        else {
            cout << num2;
        }
        cout << " = ";
        //计算结果
        int result = num1 + num2;
        if (result < 0) {
            cout << "(" << result << ")";
        }
        else {
            cout << result;
        }
        cout << endl;
        break;
    }
    case '-': {
        if (num1 < 0) {
            cout << "(" << num1 << ")";
        }
        else {
            cout << num1;
        }
        cout << " - ";
        if (num2 < 0) {
            cout << "(" << num2 << ")";
        }
        else {
            cout << num2;
        }
        cout << " = ";
        int result = num1 - num2;
        if (result < 0) {
            cout << "(" << result << ")";
        }
        else {
            cout << result;
        }
        cout << endl;
        break;
    }

    case '*': {
        if (num1 < 0) {
            cout << "(" << num1 << ")";
        }
        else {
            cout << num1;
        }
        cout << " * ";
        if (num2 < 0) {
            cout << "(" << num2 << ")";
        }
        else {
            cout << num2;
        }
        cout << " = ";
        int result = num1 * num2;
        if (result < 0) {
            cout << "(" << result << ")";
        }
        else {
            cout << result;
        }
        cout << endl;
        break;
    }

    case '/': {
        // 除法运算，需要处理除数为0的情况
        if (num2 == 0) {
            cout << "错误：除数不能为0 " << endl;
        }
        else {
            if (num1 < 0) {
                cout << "(" << num1 << ")";
            }
            else {
                cout << num1;
            }
            cout << " / ";
            if (num2 < 0) {
                cout << "(" << num2 << ")";
            }
            else {
                cout << num2;
            }
            cout << " = ";
            int result = num1 / num2;
            if (result < 0) {
                cout << "(" << result << ")";
            }
            else {
                cout << result;
            }
            cout << endl;
        }
        break;
    }

    default:
        // 处理无效运算符
        cout << "错误：无效运算符" << endl;
    }

    return 0;
}
