#include<iostream>
#include<iomanip>
using namespace std;
double high(double h, double r, int i) {
	int t = 1; double rn = 1;
	while (t <= i) {
		rn = rn * r;
		t++;
	}
	return (h * rn);
}
int main() {
	double r, h; int i;
	cout << "输入初始高度、反弹率、反弹次数：" << endl;
	cin >> h >> r >> i;
	if (h <= 0 || r < 0 || r>1 || i <= 0) {
		cout << "不合法数据!";
		return 0;
	}
	cout << "次数" << "      " << "总路程" << "      " << "反弹高度" << endl;
	double s = -h, hs = h;
	int t = 1;
	while (t <= i) {
		s = 2 * hs + s;
		hs = high(h, r, t);
		cout << setw(4) << t << "      " << setw(6) << s << "      " << setw(8) << hs << endl;
		t++;
	}
}