#include <iostream>

int main() {
	using namespace std;
	int a, b, c;
	cout << "请输入三个数据：";
	cin >> a >> b >> c;

	if (a == b && b == c) {
		cout << "三个数据都相等" << endl;
	}
	else if (a == b && a != c) {
		cout << "1,2相等" << endl;
	}
	else if (a == c && a != b) {
		cout << "1,3相等" << endl;
	}
	else if (b == c && a != b) {
		cout << "2,3相等" << endl;
	}
	else 
		cout << "三个数据都不相等" << endl;
	return 0;
}