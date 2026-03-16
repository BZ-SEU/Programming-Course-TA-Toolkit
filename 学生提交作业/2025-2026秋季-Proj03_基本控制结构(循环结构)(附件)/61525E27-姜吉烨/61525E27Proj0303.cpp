#include<iostream>
using namespace std;
int main() {
	int count = 0;
	int min1 = 0, min2 = 0;
	int num=0;
	while (true) {
		cout << "请输入一个非负整数，或者输入1来停止:";
		cin >> num;
		if (num == 1) {
			break;
		}
		if (num <= 0) {
			count++;
			if (num < min1 || count == 1) {
				min2 = min1;
				min1 = num;
			}
			else if (num < min2 || count == 2) {
				min2 = num;
			}
		}
	}
	if (count == 0) {
		cout << "未输入非负整数";
	}
	if (count == 1) {
		cout << "只输入了一个非负整数为：" << min1;
	}
	if (count >= 2) {
		cout << "总的输入的非负整数的个数为：" << count << endl;
		cout << "其中最小的两个数为：" << min1 << min2 << endl;
	}
	return 0;
}