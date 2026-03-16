#include<iostream>
#include<iomanip>
using namespace std;
double f(double x) {
	return 1.0 / x;
}
int integral_trapez(double a, double b, double eps, double& result) {
	double _s = 0;
	for (int divide = 1;; divide *= 2) {
		double s = 0;
		double a1 = a;
		for (int k = 1; k <= divide; k++) {
			double _b = a + k * (b - a) * 1.0 / divide;
			s += (f(a1) + f(_b)) * (_b - a1) / 2;
			a1 = _b;
		}
		if (abs(s - _s) < eps) {
			result = s;//result采用引用类型是为了能够将result的计算值（即积分结果）以变量形式在后续输出
			return divide;//由于divide已经是函数的返回值了，result就用引用的形式参与函数计算，这样方便输出
			break;
		}
		_s = s;
	}
}
int main() {
	double a = 1, b[7] = { 3, 0, 10.65, 0.25, 10000, 1, -1 }, eps = 1e-3, result = 0;//其实感觉这里精度不太够，可以再小一点，比如1e-5
	for (int i = 0; i < 7; i++) {
		if (a <= 0 || b[i] <= 0) {
			cout << "[1," << setw(6) << b[i] << "]   积分值:     无解" << '\n';
		}
		else if (b[i] >= a) {
			cout << "[1," << setw(6) << b[i] << "]   积分值:" << setw(9) << result << "   分割数:" << setw(3) << integral_trapez(a, b[i], eps, result) << '\n';
		}
		else {
			cout << "[1," << setw(6) << b[i] << "]   积分值:" << setw(9) << result << "   分割数:" << setw(3) << integral_trapez(a, b[i], eps, result) << '\n';
		}
	}
}
//由于分割数倍增，可以利用T2n=1/2*Tn+ h*∑f(x新增点)减少计算量提高效率