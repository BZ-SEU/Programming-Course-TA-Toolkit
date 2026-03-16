//二分法求三次函数的根
#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
int main() {
	double a, b, c, d;
	cout << "请输入一元三次方程的三个系数a,b,c,d:" << endl;
	cin >> a >> b >> c >> d;
	int rootcount = 0;
	double roots[3] = { 0.0,0.0,0.0 };
	for (double i = -10; i <= 10; ++i) {
		double left = i;
		double right = i + 1;
		double fleft = a * pow(left, 3) + b * pow(left, 2) + c * left + d;
		double fright = a * pow(right, 3) + b * pow(right, 2) + c * right + d;
		if (fabs(fleft) < 1e-6) {
			if (rootcount < 3) {
				roots[rootcount++] = left;
			}
			continue;
		}
		else if (fleft * fright < 0) {
			double mid;
			double fmid;
			while (fabs(right - left) > 1e-7) {
				mid = (left + right) / 2;
				fmid = a * pow(mid, 3) + b * pow(mid, 2) + c * mid + d;
				if (fabs(fmid) < 1e-6) {
					break;
				}
				if (fmid * fleft < 0) {
					right = mid;
					fright = fmid;
				}
				else {
					left = mid;
					fleft = fmid;
				}
			}
			if (rootcount < 3) {
				roots[rootcount++] = (left + right) / 2;
			}
		}

	}
	cout << fixed << setprecision(6);
	cout << "根为：";
	for (int i = 0; i < rootcount; ++i) {
		cout << roots[i] << "  ";
	}
	return 0;
}
//a)正确性：关于“方程的根在迭代区间的端点”的问题，我选择判断左端点处的函数值的绝对值是否小于1e-6来判断
//b)我觉得还可以用倒数来判断根的区间 导数？倒数是怎么判断的？
