#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
double f(double x) {
	return 1.0 / x;
}//定义了目标函数
int integral_trapez(double a, double b, double eps, double& result) {
	if (a <= 0 || b <= 0) {
		result = 0.0;
		return -1;
	}
	if (a == b) {
		result = 0.0;
		return 0;
	}
	bool sign = false;
	if (a > b) {
		swap(a, b);
		sign = true;
	}
	int n = 1;
	double h = (b - a) / n;
	double sum = 0.5 * (f(a) + f(b)) * h;
	double prev_sum = sum;
	while (true) {
		n = n * 2;
		h = (b - a) / n;
		double new_sum = 0.5 * prev_sum;
		for (int i = 1; i < n; i = i + 2) {
			double x = a + i * h;
			new_sum = new_sum + h * f(x);
		}
		if (fabs(new_sum - prev_sum) < eps) {
			result = sign? -new_sum : new_sum;//输出正负值
			return n;
		}
		prev_sum = new_sum;
		if (n > 1000000) {
			result = sign ? -new_sum : new_sum;
			return n;
		}
	}
}
int main() {
	double a = 1.0;
	double b[] = { 3,0,10.65,0.25,10000,1,-1 };
	double eps = 1e-3;
	for (int i = 0; i <7; i++) {
		double result;
		int n = integral_trapez(a, b[i], eps,result);
		cout << "[" << a << "," << b[i] << "]\t";
		if (n == -1) {
			cout << "积分值：无解" << endl;
		}
		else if (n == 0) {
			cout << "积分值：0\t分割数：0" << endl;
		}
		else {
			cout << "积分值：" << result << "\t分割数：" << n << endl;

		}
	}
	return 0;
}
//简答题答案如下：
//(a):c++默认值传递，若想让函数修改外部变量的值并返回，需要用到引用传递
//即&result
//(b):分割倍增的时候，每次都利用上一次的计算结果pres_sum,利用new_sum=pres_sum*0.5+新增量
//这样能简化计算步骤，避免重复计算。
//算法思想：利用梯形的面积递推关系，每次分割数翻倍时只需计算新增加的分点的函数值。