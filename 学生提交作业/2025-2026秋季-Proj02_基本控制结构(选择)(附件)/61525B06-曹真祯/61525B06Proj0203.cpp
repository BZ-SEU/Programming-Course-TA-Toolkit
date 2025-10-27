#include <iostream>
using namespace std;

int main() {
	int a, b;
	char op;
	cout << "请输入算式：";
	cin >> a >> op >> b;

	if (op == '/' && b == 0) {
		cout << "除数不能为0！" << endl;
		return 0;
	}
    if (a < 0) {
        cout << "(" <<a << ")";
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
    }

    cout << " = ";

    int result = 0;
    switch (op) {
    case '+':
        result = a + b;
        break;
    case '-':
        result = a - b;
        break;
    case '*':
        result = a * b;
        break;
    case '/':
        result = a / b;
        break;
    default:
        cout << "无效的操作符！" << endl;
    }

    if (result < 0) {
        cout << "(" << result << ")" << endl;
    }
    else {
        cout << result << endl;
    }
    return 0;
}