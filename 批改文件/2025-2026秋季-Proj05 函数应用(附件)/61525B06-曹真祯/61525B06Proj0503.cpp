#include <iostream>
#include<cmath>
#include<iomanip>

using namespace std;

double f(double x) {
	double fx = 1.0 / x;
	return fx;
}

int integral_trapez(double a, double b, double eps, double& result) {    
	if (a <= 0 || b <= 0) {
		return 0;
	}

	int n = 1;
	double previous_result = (f(b) + f(a)) * (b - a) / 2.0;
	double current_result = 0;
	double error = INT_MAX;

	while (error >= eps) {
		n *= 2;
		double h = (b - a) / n;
		double sum= (f(b) + f(a)) / 2.0;
		for (int i = 1; i < n; ++i) {
			sum += f(a + i * h);
		}
		current_result = sum * h;
		error = fabs(current_result - previous_result);

		previous_result = current_result;
	}

	result = current_result;
	return n;
}

int main() {
	double a = 1, b_array[7] = { 3, 0, 10.65, 0.25, 10000, 1, -1 };
	double eps = 1e-3;
	double result;

	for (int i = 0; i < 7; ++i) {
		double b = b_array[i];
		cout << "[" << a << "," << right << setw(5) << b << "]\t积分值：";

		int m = integral_trapez(a, b, eps, result);
		if (m == 0) {
			cout << "无解" << endl;
		}
		else {
			cout << left << setw(8) << result << "\t分割数：" << left << setw(3) << integral_trapez(a, b, eps, result) << endl;
		}
	}
	return 0;
}

/*
a)函数需要返回两个结果：分割数n（通过返回值）和积分结果result（通过引用参数）
b)迭代，利用前一次的信息；判定无效输入并立即返回
*/