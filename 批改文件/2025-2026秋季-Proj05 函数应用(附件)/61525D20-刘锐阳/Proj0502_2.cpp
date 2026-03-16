//算法思想：根据表达式：第i次反弹高度=第i-1次反弹高度*反弹率，借助函数的调用进行层层计算。
#include<iostream>
#include<iomanip>
using namespace std;
double high(double h, double r, int i,int n,double&sum);
int main() {
	double h, r;
	int n;
	double sum = 0;
	cout << "请输入小球的初始高度，反弹率和反弹次数：";
	cin >> h >> r >> n;
	if (r < 0||r > 1) {
		cout << "反弹率要在0和1之间" << endl;
		return 0;
	}
	if (n <= 0) {
		cout << "反弹次数需要大于等于1次" << endl;
		return 0;
	}
	cout << setw(12) << "次数" << setw(12) << "总路程" << setw(12) << "反弹高度" << endl;

	high(h, r, 1,n,sum);
	return 0;
}
double high(double h, double r, int i, int n, double& sum) {
	if (i == 1) {
		sum = sum + h;
	}
	else {
		sum = sum + 2 * h;
	}
	cout << setw(12) << i << setw(12) << sum << setw(12) << h << endl;
	if (i == n) {
		return h;
	}
	return high(h * r, r, i + 1, n, sum);
}