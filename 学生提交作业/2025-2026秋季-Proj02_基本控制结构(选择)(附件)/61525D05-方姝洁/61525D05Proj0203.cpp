//calculator
#include<iostream>
#include<cstring>
using namespace std;

int main() {
	double str1,str3;
	char str2;
	cout << "calculator:" << endl;
	cin >> str1 >> str2 >> str3;
	double sum{};
	if (str2 == '+') {
		sum = str1 + str3;
	}
	if (str2 == '-') {
		sum = str1 - str3;
	}
	if (str2== '*') {
		sum = str1 * str3;
	}
	if (str2== '/') {
		if (str3 == 0) {
			cout << "除数不能为0！" << endl; // 怎么又是中英文混杂
			return 0;
		}
		else {
			sum = str1/ str3;
		}
	}
	//output
	if (str1 < 0) {
		cout << "(" << str1 << ")";
	}
	else {
		cout << str1;
	}
	cout << str2;
	if (str3 < 0) {
		cout << "(" << str3 << ")";
	}
	else {
		cout << str3;
	}
	cout << "=";
	if (sum < 0) {
		cout << "(" << sum << ")"<<endl;
	}
	else {
		cout << sum<<endl;
	}
}