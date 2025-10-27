#include<iostream>
using namespace std;
int main() {
	int a, b, c;
	cout << "请输入三个整数" << endl;
	cin >> a >> b >> c;
	if (a == b && a == c) {
		cout << "三个数据都相等" << endl;
	}
	else if (a == b) {
		cout << "第一个数和第二个数相等" << endl;
	}
	else if (a == c) {
		cout << "第一个数和第三个数相等" << endl;
	}
	else if (b == c) {
		cout << "第二个数和第三个数相等" << endl;
	}
	else {
		cout << "三个数据都不相等" << endl;
	}
	return 0;
}