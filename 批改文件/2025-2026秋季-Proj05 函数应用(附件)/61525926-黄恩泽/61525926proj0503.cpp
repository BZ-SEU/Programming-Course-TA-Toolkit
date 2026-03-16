#include <iostream>
#include <cmath> //包含fabs函数!
using namespace std;
int integral_trapez(double a, double b, double eps, double& result);            //用引用类型的result才能在输出分割数的同时将积分结果代回引用处
static int sep = 1;
int main() {
	double a = 1, b[7] = { 3,0,10.65,0.25,10000,1,-1 }, eps = 1e-3;
	int i, j;
	for (j = 0; j <= 6; j++) {
		if (b[j] <= 0) {
			cout << "[1," << b[j] << "]\t" << "积分值：无解\t" << endl;
		}
		else {
			if (b[j] == 1)
				cout << "[1," << b[j] << "]\t" << "积分值：0\t" << "分割数：1\t" << endl;
			else {
				double r = 0;
				sep = 1;
				int s = integral_trapez(a, b[j], eps, r);
				cout << "[1," << b[j] << "]\t" << "积分值：" << r << "\t" << "分割数：" << s << "\t" << endl;
			}
		}
	}

	return 0;
}

int integral_trapez(double a, double b, double eps, double& result) {
	double m = result;
	double h = (b - a) / (sep + 1);
	result = 0;
	for (int i = 1; i <= sep+1; i++) {
		result = result + 0.5 * h * (1 / (1 + (i - 1) * h) + 1 / (1 + i * h));           //在函数中使用循环来减少调用函数的次数，提高效率
	}
	if (fabs(m - result) <= eps)
		return sep;
	else {
		sep = 2 * sep;
		return integral_trapez(a, b, eps, result);
	}
}