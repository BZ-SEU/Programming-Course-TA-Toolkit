//递推法
#include <iostream>
#include <iomanip>
using namespace std;

double high(double h, double r, int i) {
	double current_h = h;
	for (int j = 0; j < i; ++j)
		current_h *= r;
	return current_h;
}

int main() {
	double h, r;
	int n;

	cout << "请输入初始高度、反弹率、反弹次数：";
	cin >> h >> r >> n;

	cout << setw(6) << "次数" << setw(8) << "总路程" << setw(12) << "反弹高度" << endl;

	double total_route = h;
	for (int i = 1; i <= n; ++i) {
		if (i == 1) {
			total_route = h;
		}
		else {
			//第 i 次触地时，新增路程 = 2 * 第 (i-1) 次反弹高度
			//而第 (i-1) 次反弹高度 = high(h, r, i-1)
			total_route += 2 * high(h, r, i - 1);
		}

		cout << setw(6) << i
			<< setw(8) << fixed << setprecision(0) << total_route
			<< setw(12) << fixed << setprecision(2) << high(h, r, i) << endl;  // 输出精度太低了
	}
	return 0;
}