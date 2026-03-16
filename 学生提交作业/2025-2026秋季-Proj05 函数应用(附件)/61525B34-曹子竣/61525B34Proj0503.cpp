#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
int integral_trapez(double a, double b, double eps, double& result) {
	result = 0;
	if (a <= 0 || b <= 0) {
		cout << "[" << a << "," << setw(6) << b << "]    积分值：无解" << endl;
	}
	else {
		for (int n = 1; 1; n*=2) {
			double a1 = a;
			double s = 0;
			for (int i = 1; i <= n; i++) {
				double b1 = a1 + (b - a) / n;
				s = s + ((1 / a1 + 1 / b1) * (b - a) / n) / 2;
				a1 = b1;
			}
			if (fabs(s - result) >= 1e-3) {
				result = s;
			}
			else {
				cout << "[" << a << "," << setw(6) << b << "]    积分值：" << result << "    分割数：" << n << endl;
				return n;
				break;
			}
		}
	}
}
int main() {
	cout << "我再说一遍，函数要开始积分了" << endl;
	cout << "函数名字叫做X分之一，积分区间是小诶到小逼，a=1,兄弟给个b:" << endl;
	double result;
	for (int m = 0; 1; m++) {
		double b;
		cin >> b;
		integral_trapez(1, b, 1e-3, result);
	}
}
//a) 可能是为了方便在main函数里把return提出来用吧，虽然我这里体现不出来。
//b) 只把每次多的节点算算就行，但是好像好难写的样子。