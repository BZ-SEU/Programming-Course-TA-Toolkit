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
		return 0;
	}
	int n = 1;
	double h = b - a;
	double prev_result = 0.5 * h * (f(a) + f(b));
	double current_result;
	do {
		n *= 2;
		h = (b - a) / n;
		double sum = 0;
		for (int i = 1; i < n; i += 2) {
			double x = a + i * h;
			sum += f(x);
		}
		current_result = 0.5 * prev_result + h * sum;
		if (fabs(current_result - prev_result) < eps) {
			break;
		}
		prev_result = current_result;
	} while (true);
	result = current_result;
	return n;
}
int main() {
	//测试数据
	double test[] = { 3,0,10.65,0.25,10000,1,-1 };
	int test_count = sizeof(test) / sizeof(test[0]);
	double a = 1.0;
	double eps = 1e-3;
	cout << fixed << setprecision(6);
	for (int i = 0; i < test_count; i++) {
		double b = test[i];
		double result;
		cout << "[" << a << "," << b << "]";
		if (b <= 0 || a <= 0) {
			cout << "无解" << endl;
			continue;
		}
		int n = integral_trapez(a, b, eps, result);
		if (b < a) {
			result = -result;
		}
		cout << "积分值：" << result << "分割数：" << n << endl;
	}
	return 0;
}
/*采用引用类型的原因：允许函数直接修改调用者传递的变量，并使得函数可以返回积分结果和分割数两个值。
提高效率的方法：将每次分割次数加倍*/