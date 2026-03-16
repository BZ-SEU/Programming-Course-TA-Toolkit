#include<iostream>
//递归法
using namespace std;
double high(double h, double r, double i) {
	if (i == 1) return h*r;
	else return high(h, r, i - 1) * r;
}
int main() {
	cout << "依次输入原始高度，反弹率，反弹次数：" << endl;
	double h, r, i;
	cin >> h >> r >> i;
	cout << "次数\t总路程\t反弹高度" << endl;
	double sum = h;
	cout << "1\t" << sum << "\t" << h*r << endl;
	for (int i = 2; i <= 10; i++) {
		sum += high(h, r, i-1) * 2;
		cout << i << "\t" << sum << "\t" << high(h, r, i) << endl;
	}
	return 0;
}
//思路：每一个High调用前面的high递归
//递推更好，递归更占内存，反复计算