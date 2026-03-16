#include<iostream>
#include<cmath>
#include<fstream>
using namespace std;
int main() {
	cout << "可逆素数为：" << endl;
	int i = 2;
	int count1 = 0, count2 = 0;
	int fanxushu = 0;
	int a;
	ofstream ofile("res.txt");
	for (i = 2;i <= 1000;i++) {
		count1 = 0;
		for (a = 2;a < i;a++) {		//！ 可优化，a<=sqrt(i)
			if (i % a == 0)
				break;
			else {
				count1++;
			}
		}
		if (count1 == i - 2) {//此时的i为素数，以下判断其反序数
			fanxushu = 0;
			int t = i;
			while (t > 0) {
				fanxushu = fanxushu * 10 + t % 10;
				t = t / 10;
			}
			count1 = 0;
			for (a = 2;a < fanxushu;a++) {		//! 同上，可优化
				if (fanxushu % a == 0)
					break;
				else {
					count1++;
				}
			}
			if (count1 == fanxushu - 2) {
				cout<< i << endl;
				ofile << i << endl;
				count2++;
			}
		}
	}
	cout << "1000以内的可逆素数个数为" << count2 << endl;
	ofile<< "1000以内的可逆素数个数为" << count2 << endl;
	ofile.close();
	return 0;
}