#include<iostream>
#include<iomanip>;
using namespace std;
double high(double h, double r, int i) {
	if (i == 0) return 1;
	else if (i == 1) return r*h;
	else return r*high(h, r, i - 1);
}
int main() {
	double h, r;
	int i;
	double s=0;
	cout << "请输入初始高度、反弹率、反弹次数" << endl;
	cin >> h >> r >> i;
	cout << setw(8) << "次数" << setw(12) << "总路程" << setw(12) << "反弹高度" << endl;
	for (int k = 1;k <= i;k++) {
		if (k == 1) s = h;
		else s += 2*high(h, r, k-1);
		cout << setw(8) << k << setw(12) << s << setw(12) << high(h, r, k) << endl;
	}
}//我使用递归法，反复调用求高度函数，再利用循环打出信息，每次运算有大量重复，函数看起来不明了，循环语句不简洁。我认为递推法更好