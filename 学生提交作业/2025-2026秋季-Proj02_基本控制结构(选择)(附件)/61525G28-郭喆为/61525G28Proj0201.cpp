#include<iostream>
using namespace std;
int main() {
	int a, b, c;
	cout << "请输入三个整数：";
	cin >> a >> b >> c;
	if (a == b && b == c) {
		cout << "三个数据都相等" << endl;
	}
	else {
		if (a == b) {
			cout << "1,2相等";
		}
		else {
			if (b == c) {
				cout << "2,3相等";
			}
			else {
				if (a == c) {
					cout << "1,3相等";
				}
				else {
					cout << "三个数据都不相等";
				}
			}
		}
	}





}