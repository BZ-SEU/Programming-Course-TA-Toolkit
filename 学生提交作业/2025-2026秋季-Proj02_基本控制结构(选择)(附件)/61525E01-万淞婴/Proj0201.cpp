#include<iostream>
using namespace std;
int main()
{
	cout << "输入三个整数";
	int a, b, c;
	cin >> a >> b >> c;
	if (a == b && b == c) {
		cout << "三个数据相等";

	}
	else if (a == b && b != c) {
		cout << "第一个数和第二个数相等但与第三个数不等";
	}
	else if (a == c && b != c) {
		cout << "第一个数和第三个数相等但与第二个数不等";
	}
	else if (b == c && a != c) {
		cout << "第二个数和第三个数相等但与第一个数不等";
	}
	else {
		cout << "三个数均不相等";
	}
	return 0;
}