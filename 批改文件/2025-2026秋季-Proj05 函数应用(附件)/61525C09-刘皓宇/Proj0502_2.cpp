#include<iostream>
#include<iomanip>
using namespace std;
double high(double h, double r, int i) {
	if (i == 0)
		return h;
	return r * high(h, r, i - 1);
}
int main() {
	double h, r;
	int n;
	cout << "请输入初始高度，反弹率，反弹次数";
	cin >> h >> r >> n;
	cout << "次数/t总路程/t/t反弹高度" << endl;
	double s = 0;
	for (int i = 1; i <= n; i++) {
		if (i == 1) {
			s = h;
		}
		else {
			s += 2 * high(h, r, i - 1);
		}
		double bounce_h = high(h, r, i);
		cout << i << "/t" << fixed << setprecision(2) << s << "/t/t" << bounce_h << endl;
	}
	return 0;
}
/*递归法设计思想：通过函数自调用来分解问题。第i次反弹高度=反弹率×第（i-1)次反弹高度*/