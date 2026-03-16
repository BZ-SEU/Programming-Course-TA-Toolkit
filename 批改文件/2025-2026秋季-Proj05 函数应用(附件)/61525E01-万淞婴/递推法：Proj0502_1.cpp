#include<iostream>
//递推法
using namespace std;
int main() {
	cout << "依次输入原始高度，反弹率，反弹次数：" << endl;
	double h, r, i;
	cin >> h >> r >> i;
	cout << "次数\t总路程\t反弹高度" << endl;
	double sum = h;
	double high = h*r;
	cout << "1\t" << sum << "\t" << high << endl;
	for (int i = 1; i < 10; i++) {
		double a = high;
		high = high * r;
		sum += a * 2;
		cout << i+1 << "\t" << sum << "\t" << high << endl;
	}
	return 0;
}
//思路：每次循环在前面的基础上*r;