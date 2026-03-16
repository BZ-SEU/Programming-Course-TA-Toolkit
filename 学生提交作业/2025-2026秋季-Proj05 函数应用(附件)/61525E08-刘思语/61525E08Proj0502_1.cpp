#include<iostream>
#include<cmath>
using namespace std;
double high(double h, double r, int i) {
	for (int j = 1; j <= i; ++j) {
		h = h * r;//当前反弹高度是上一次的r倍
	}
	return h;
}
int main() {
	double h{ 0 }, r{ 0 }, s{ h };
	int i{ 0 };
	cout << "请输入初始高度，反弹率，反弹的次数：" << endl;
	cin >> h >> r >> i;
	cout << "次数\t总路程\t反弹高度";
	cout << endl;
	double m{ 0 };
	m = h;
	for (int k= 1; k<= i; ++k) {
		double n = h;//储存前一次高度
		h = high(m, r, k);
		if (k == 1) { s = n; }//第一次路程只有下落高度
		else {
			s += 2 * n;//第j次等于初始高度加前一次反弹来回。本来我是把s加进函数里的，但我不会。二编：写第三题的时候我知道怎么弄了，但已经写完这题了就先不改了。
		}
		cout << k<< '\t';
		cout << s << '\t' << h << '\t';
		cout << endl;
	}
	return 0;
}
/*显而易见递推的代码更短，且不用调度自身，效率更高*/