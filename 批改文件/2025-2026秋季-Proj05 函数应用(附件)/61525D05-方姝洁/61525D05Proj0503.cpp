#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;

inline double f(double x) {
	if (x == 0) { 
		cout << "除0错误" << endl;
		return 0;
	}
	else return 1.0 / x;
}

double s(double a, double b, int n) {
	double step = fabs(a - b) / n;
	double area{ 0 };
	for (int j = 0; j <= n - 1; ++j) {
		double h1 = f(a + j * step);
		double h2 = f(a + step + j * step);
		area += (h1 + h2) * step / 2;
	}
	return area;
}//梯形积分法

int integral_trapez(double a, double b, double eps, double& result) {//此处要求a<=b
	if (eps <= 0) {
		cout << "精度错误" << endl;
		return 1;
	}
	else {
		int i{ 1 }, j(0), max_iteration{ 1000 };
		double area{};//上次积分结果
		double area_{};//本次积分结果
		do {
			area = s(a, b, i);
			i = i * 2;
			area_ = s(a, b, i);
			j++;
			if (j > max_iteration) {
				cout << "迭代错误" << endl;
				break;
			}
		} while (fabs(area - area_) >= eps);
		result = area_;
		return i;
	}
}

int main() {
	double a, b, eps, result;
	int sign;
	cout << "输入积分区间[a, b] ";
	cin >> a >> b;
	cout << "\n求解精度 eps ";
	cin >> eps;
	cout << "[" << setw(4) << a << "," << setw(4) << b << "]    ";
	cout << "积分值:";
	if (b <= 0 || a <= 0) {
		cout << "无解" << endl;
		return 1;
	}
	if (b >= a) sign = 1;
	if (b < a) sign = -1;//确定符号

	int N = integral_trapez(a, b, eps, result);
	result *= sign;
	cout << setw(8) << result << "    分割数：" << setw(8) << N << endl;
}

//函数中有多个返回值，因此引用变量可以更高效的表示其中一个返回值
//我把f(x)函数转为inline形式，减少后期调用对空间的占用