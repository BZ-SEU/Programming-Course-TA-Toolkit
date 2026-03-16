//采用梯形分割法来计算函数定积分的值
#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
double f(double x) {
	return 1.0 / x;
}
int integral_trapez(double a, double b, double eps, double& result);
int main() {
	double result = 0, eps = 1e-3;
	double a = 1, b[7] = { 3,0,10.65,0.25,10000,1,-1 };
	for (int i = 0; i <= 6;i++) {
		integral_trapez(a, b[i], eps, result);
	}
}
int integral_trapez(double a, double b, double eps, double& result) {
	if (a <= 0 || b <= 0) {
		cout << "[" << fixed << setprecision(2) << a << "," << setw(10) << b << "]"  << "积分值:无解" << endl;
		return -1;
	}
	if (b < a) {
		swap(a, b);
	}
	if (fabs(a - b) < 1e-10) {
		result = 0;
		cout << "[" <<fixed<<setprecision(2)<< a << "," << setw(10) << b << "]"  << "积分值:" << result  << "分割数：" << 0 << endl;
		return 0;
	}
	int n = 1;
	double result_last = 0, result_now = 0;
	while (1) {
		result_now = 0;
		double h = (b - a) / n;
		for (int j = 1; j <= n; j++) {
			double s = (f(a + h * (j - 1)) + f(a + h * j)) * h * 0.5;
			result_now += s;
		}
		if (fabs(result_last - result_now) < eps) {
			result = result_now;
			cout << "[" << fixed << setprecision(2) << a << "," << setw(10) << b << "]"  << "积分值:" << result  << "分割数：" << n << endl;
			return n;
		}
		else {
			result_last = result_now;
			n *= 2;
		}
		
	}
}
//函数只能返回一个值，这里返回了n，对result使用引用型参数，在有需要的情况下，可以在后续的程序中使用该值；
//我使用的逐步加密分隔空间的方法；基本思想是：先使用较小的n值计算，在不满足精度的条件下，将分割数翻倍，再来计算，减少计算量