//实现三个整数的比较并且输出比较的结果
#include<iostream>
#include<cmath>
using namespace std;
int main() {
	int num1, num2, num3;
	cout << "请输入三个整数:";
	cin >> num1 >> num2 >> num3;
	if (num1 == num2 && num1 == num3) {
		cout << "三个数据都相等";
	}
	else if (num1 == num2, num1 != num3) {
		cout << "1,2相等";
	}
	else if (num1 == num3, num1 != num2) {
		cout << "1,3相等";
	}
	else if (num2 == num3, num1 != num3) {
		cout << "2,3相等";
	}
	else cout << "三个数据都不相等" << endl;
	return 0;
}