#include<iostream>
using namespace std;
int main() {
	int a, b, c;
	cout << "输入三个整数";
	cin>>a>>b>>c;
	if (a == b && a == c) { cout << "输入数据都相等" << endl; }
	else if ((a == b && a != c)||(a == c && a != b)||(b ==c && a != b)){
		cout << "俩个数据相等" << endl; // 哪两个数相等？？需要分开说明
	}
	else if (a != b||a != c||b!=c) {
		cout << "三个数据均不同" << endl;
	}
	return 0;
}


