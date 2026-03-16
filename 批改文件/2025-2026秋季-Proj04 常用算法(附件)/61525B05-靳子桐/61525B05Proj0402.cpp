#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;

double f(double x, double a, double b, double c, double d) {
	return a * x * x * x + b * x * x + c * x + d;
}

void findroots(double a, double b, double c, double d) {
	double roots[3];
	int rcount = 0;
	for (double left = -10.0; left < 10.0 && rcount < 3; left++) {
		double right = left + 1.0;
		double fleft = f(left, a, b, c, d);
		double fright = f(right, a, b, c, d);

		if (fabs(fleft) < 1e-6) {
			roots[rcount++] = left;
			continue;
		}

		if (fleft * fright < 0) {
			double mid;
			while (right - left > 1e-8) {
				mid = (left + right) / 2;
				double fmid = f(mid, a, b, c, d);
				if (fabs(fmid) < 1e-6) {
					break;
				}
				if (fleft * fmid < 0) {
					right = mid;
					fright = fmid;
				}
				else {
					left = mid;
					fleft = fmid;
				}
			}
			roots[rcount++] = mid;
		}
	}
	if (rcount < 3 && fabs(f(10.0, a, b, c, d)) < 1e-6) {
		roots[rcount++] = 10.0;
	}

	for (int i = 0; i < rcount; i++) {
		cout << fixed<<setprecision(6) << roots[i];
		if (i < rcount - 1)cout << " ";
	}
	cout << endl;
 }
int main() {
	double a, b, c, d;
	cout << "请输入一元三次方程各项系数a,b,c,d: " << endl;
	cin >> a >> b >> c >> d;
	findroots(a, b, c, d);
	return 0;
}

//正确性：先检查左端点，循环后检查右端点
//效率：找到3个根后停止运行