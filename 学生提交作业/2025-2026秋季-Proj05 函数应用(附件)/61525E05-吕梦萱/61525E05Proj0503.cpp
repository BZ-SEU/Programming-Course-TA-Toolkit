//梯形积分法
#include<iostream>
#include<iomanip>
using namespace std;

//自定义被积分函数
double f(double x) {
	double y = 1.0 / x;
	return y;
}

//梯形积分法自定义函数
int integral_trapez(double a, double b, double eps, double& result) {
	if (a == b) {
		result = 0;
		return 1;
	}
	int n = 2;
	double error = 1;
	while (error > eps) {

		double result0 = result;
		result = 0;
		double divide = fabs(b - a) / (1.0 * n);
		int i;
		for (i = 0; i <= n - 1; i++) {
			if (a <= b) {
				result = result + (f(a + i * divide) + f(a + i * divide + divide)) * divide / 2;
			}
			else {
				result = result + (f(b + i * divide) + f(b + i * divide + divide)) * divide / 2;
			}
		}
		error = fabs(result - result0);
		n = n * 2;
	}
	return n;
}

//测试积分计算方法的正确性
int main() {
	double a = 1, b[] = { 3,0,10.65,0.25,10000,1,-1 }, result = 0, eps = 1e-3;
	int j = 0;
	for (j; j <= 6; j++) {
		if (b[j] <= 0) {
			cout << "[1," << setw(6) << b[j] << "]\t积分值：无解" << endl;
		}
		else {
			int n = integral_trapez(a, b[j], eps, result);
			cout << "[1," << setw(6) << b[j] << "]\t积分值：" << result << "\t分割数：" << n << endl;
		}
	}
}

//a.因为这样可以在返回分割数的同时返回积分值。
//b.可以只计算一次端点值来提高效率。
//基本思想是通过迭代以直代曲不断逼近最终结果。

