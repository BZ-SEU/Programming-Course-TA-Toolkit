//递归法
#include <iostream>
#include <iomanip>
using namespace std;

double high(double h, double r, int i) {
	if (i <= 0) return h;           // i=0 时为初始高度
	if (i == 1) return h * r;
	return high(h, r, i - 1) * r;
}

int main() {
	double h, r;
	int n;

	cout << "请输入初始高度、反弹率、反弹次数：";
	cin >> h >> r >> n;

	cout << setw(6) << "次数" << setw(8) << "总路程" << setw(12) << "反弹高度" << endl;

	double total = h;  //初始下落
	for (int i = 1; i <= n; ++i) {
		double bounce_h = high(h, r, i);
		if (i > 1)
			// 上一次反弹高度 = bounce_h / r
			total = total + 2 * (bounce_h / r);

		cout << setw(6) << i
			<< setw(8) << fixed << setprecision(0) << total
			<< setw(12) << fixed << setprecision(2) << bounce_h << endl;
	}
	return 0;
}