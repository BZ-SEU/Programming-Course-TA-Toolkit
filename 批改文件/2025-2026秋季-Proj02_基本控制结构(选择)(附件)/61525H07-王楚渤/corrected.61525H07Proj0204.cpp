#include<iostream>
using namespace std;
int answer;
int main() {
	char compute;
	int a, b;
	cout << "请输入计算式" << endl;
	cin >> a >> compute >> b;
	if (compute==47 && b == 0) {
		cout << "除数不能为0" << endl;
	}
	else {
		switch (compute) {
		case '+':answer = a + b;break;
		case '-':answer = a - b;break;
		case '*':answer = a * b;break;
		case '/':answer = a / b;break;
		}
		if (a >= 0 && b >= 0) {
			cout << a << compute << b << '=' << answer << endl;
		}
		else if (a >= 0 && b < 0) {
			cout << a << compute << "(" << b << ")" << "=" << answer << endl;
		}
		else if (a < 0 && b >= 0) {
			cout << "(" << a << ")" << compute << b << '=' << answer << endl;
		}
		else {
			cout << "(" << a << ")" << compute << "(" << b << ")" << "=" << answer << endl;
		}
	}		
}
		
	