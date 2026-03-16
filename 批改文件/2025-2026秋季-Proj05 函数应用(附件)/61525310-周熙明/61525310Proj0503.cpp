#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;

double f(double x) {
	return 1 / x;
}

int integral_trapez(double a, double b, double eps, double& result) {
	if (b <= 0 || a <= 0) {
		result = -1;
		return -1;
	}
	double S = f(b) + f(a);
	int tmax = 50, t = 1;
	eps = eps * 2 / (b - a);
	while (t < tmax) {
		double s = 0;
		double p = pow(2, t);
		for (int i = 1; i < p; i = i + 2)
			s = 2 * f((i * a + (p - i) * b) / p) + s;
		if (fabs(S - s) / pow(2, t) < fabs(eps))
			break;
		S = S + s;
		t++;
	}
	result = S * (b - a) / pow(2, t);
	return  pow(2, t - 1);
}
int main() {
	double a = 1, eps = 1e-3, result = 0, d;
	double b[7] = { 3,0,10.65,0.25,10000,1,-1 };
	for (int i = 0; i < 7; i++) {
		d = integral_trapez(a, b[i], eps, result);
		if (result == -1) {
			cout << "[" << a << "," << setw(8) << b[i] << "]"
				<< "      " << "积分值：" << "无解" << endl;
		}
		else {
			cout << "[" << a << "," << setw(8) << b[i] << "]"
				<< "      " << "积分值：" << setw(8) << result
				<< "      " << "分割数" << setw(8) << d << endl;
		}
	}
}
/*return只能返回一个数据，而使用引用格式利于将两个格式同时返回
使用数学推导，达成每个函数值都仅仅计算一次来提高效率
将梯形面积求解简化为函数值加减后做乘除法，通过计算差是否达到误差允许要求来判断适宜分割数
然后将在判断时已经计算好的和与刚刚判断的新分割函数值和加起来并求面积*/