//利用递归的方法来求得反弹的高度
#include<iostream>
#include<iomanip>
using namespace std;
double high(double h, double r, int i);
int main() {
	double h = 0, r = 0;
	int i = 0;
	cout << "请输入初始高度h，反弹率r,反弹次数i：";
	cin >> h >> r >> i;
	double sum = h;
	cout << "次数" << setw(12) << "总路程" << setw(12) << "反弹高度" << endl;
	for (int j = 1; j <= i; j++) {
		cout << j << setw(12) << sum << setw(12) << high(h, r, j) << endl;
		sum += high(h, r, j)*2;
	
	}
}
double high(double h, double r, int i) {
	if (i == 1) {
		return h * r;
	}
	return high(h, r, i - 1) * r;
}
//设计思想：通过递归的方法把第i次分解为第i-1次*r的方式来递归，并且把i等于1时作为出口来得到第i 次反弹得到的高度