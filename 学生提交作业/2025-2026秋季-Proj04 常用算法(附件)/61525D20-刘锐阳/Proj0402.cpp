#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
int main() {
	double a, b, c, d;
	double roots[3] = { 0 };
	int count = 0;
	cout << "please enter the value of a,b,c,d:" << endl;
	cin >> a >> b >> c >> d;
	if (abs(a) <= 1e-6) {
		cout << "please enter a correct 'a'" << endl;
		return 0;
	}
	else {
		double sx = -10.0, ex;
		while (sx <= 10 && count < 3) {
			ex = sx + 1;
			if (ex > 10.0)ex = 10.0;
			double fex = a * pow(ex, 3) + b * pow(ex, 2) + c * ex + d;
			double fsx = a * pow(sx, 3) + b * pow(sx, 2) + c * sx + d;
			//解决端点为解的情况
			if (abs(fsx) <= 1e-6) {
				roots[count++] = sx;
				sx = ex;
				continue;
			}
			if (abs(fex) <= 1e-6){
				roots[count++] = ex;
				sx = ex;
				continue;
				//下面进行二分法
			}
			if (fsx * fex > 0) {
				sx = ex;//该区间无解，直接跳过到下一组
			}
			else if (fsx * fex < 0) {
				double left = sx, right = ex;
				double mid, fmid;

				while (right-left > 1e-6) {
					mid = (right+left) / 2;
					fmid = a * pow(mid, 3) + b * pow(mid, 2) + c * pow(mid, 1) + d;
					double fleft = a * pow(left, 3) + b * pow(left, 2) + c * pow(left, 1) + d;
					if (abs(fmid) <= 1e-6) {
						break;//找到解了，直接退出循环
					}
					if (fmid * fleft < 0) {
					  right = mid;

					}
					else {
					  left = mid;
					}
					
				}
				roots[count++] = (left + right) / 2;//记录解
				sx = ex;
			}

		}
	}

	for (int i = 0; i < count; i++) {
		cout << setw(12) << roots[i];
	}
	cout << endl;
	if (count ==0) {
		cout << "no real roots in this interval" << endl;
	}

	return 0;
}