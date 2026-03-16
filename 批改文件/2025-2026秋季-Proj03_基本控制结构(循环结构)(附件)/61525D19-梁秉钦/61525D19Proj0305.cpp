#include<iostream>
using namespace std;

int main() {
	cout << "请输入一个正整数n(n<=50): ";
	int n;
	cin >> n;
	cout << endl;
	int sum = 0;		//? 数据类型
	int value = 1;
	for (int i = 1; i <= n; i++) {
		value *= i;
		sum += value;

	}
	cout << sum;		//? 输出格式不合题意
	return 0;
}