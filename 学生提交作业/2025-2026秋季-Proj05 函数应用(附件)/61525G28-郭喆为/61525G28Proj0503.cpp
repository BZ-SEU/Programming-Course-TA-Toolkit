#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
double f(double x) {
	return 1.0 / x;
}
int integral_trapez(double a, double b, double eps, double& result) {
	if (a <= 0 || b <= 0) {
		result = 0;
		return -1;//判断区间是否在有效范围内
	}int n = 1;//初始分割数
	double h = (b - a) / n;//初始步长
	double current = h * (f(a) + f(b)) / 2.0;
	double r;//保存积分结果
	do {
		r = current;
		n *= 2;
		h = (b - a) / n;
		current = 0.0;
		for (int i = 0; i < n; ++i) {

			double x0 = a + i * h;//第i个梯形的左端点
			double x1 = x0 + h;//第i个梯形的右端点
			current += h * (f(x0) + f(x1)) / 2.0;
		}
	} while (fabs(current - r) >= eps);
	result = current;
	return n;
}int main() {
	double a = 1.0;
	double b[7] = { 3.0,0.0,10.65,0.25,10000.0,1.0,-1.0 };
	double eps = 1e-3;
	cout << fixed << setprecision(3);
	for (int i = 0; i <= 6; i++) {
		double result;
		int n = integral_trapez(a, b[i], eps, result);
		cout << "[" << a << "," << b[i] << "]";
		if (n == -1) {
			cout << "无解" << endl;
		}
		else {
			cout << "积分值：" << result << "分割数：" << n << endl;
		}

	}
}/*
 a) 只有引用类型才能将函数内部变量的变化传递给外部从而修改外部变量的值
 从而传出积分的结果
 b) 可引进递推法加快积分求解效率
 */