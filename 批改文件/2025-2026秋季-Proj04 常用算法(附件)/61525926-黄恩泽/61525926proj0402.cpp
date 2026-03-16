#include <iostream>
using namespace std;

int main() {
	double a = 0, b = 0, c = 0, d = 0, x1 = 11, x2 = 11, x3 = 11, m, n, p, q, t, k, l, g;
	cout << "输入方程系数a,b,c,d:" << endl;
	cin >> a >> b >> c >> d;
	for (m = -10; m <= 9; m++) {		//? 按题目要求，搜索区间[-10,10]
		n = m + 1;
		p = a * m * m * m + b * m * m + c * m + d;
		q = a * n * n * n + b * n * n + c * n + d;
		if (p * q > 0)
			continue;
		else {
			if (x1 == 11) {
				if (p == 0) {           //对端点为0的情况单独讨论
					x1 = x2;
					x2 = x3;
					x3 = m;
					continue;
				}
				else {
					if (q == 0) {
						x1 = x2;
						x2 = x3;
						x3 = n;
						m++;
						continue;
					}
					else {
						//用题述步长和二分法求出解
						t = 0.5 * (m + n);
						for (k=m ,l=n;  fabs(a * t * t * t + b * t * t + c * t + d) >= 1e-6; t = 0.5 * (k + l)) {
							g = a * k * k * k + b * k * k + c * k + d;
							if (g * (a * t * t * t + b * t * t + c * t + d) > 0) {
								k = t;
							}
							else {
								l = t;
							}
						}
						x1 = x2;
						x2 = x3;
						x3 = t;            //三个解向前代入，这样就不用写三遍循环分别求,从而提高效率  
					}
				}
			}
		}
	}
	if (fabs(x1) > 10 or fabs(x2) > 10 or fabs(x3) > 10 or fabs(x1 - x2 )< 1 or fabs(x1 - x3) < 1 or fabs(x2 - x3) < 1)
		cout << "没有符合条件的解";
	else {
		cout << x1 << "    " << x2 << "    " << x3 << "    " << endl;
	}

	return 0;
}