#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;

double f(double x) {
	return 1 / x;
}
int integral_trapez(double a, double b, double eps, double& result) {
	if (a <= 0 or b <= 0) {
		return 0;
	}
	if (a > b) {
		double t = b;
		b = a;
		a = t;
	}
	if (a == b) {
		result = 0;
	}
	int n = 1;
	double value1 = (b - a) * (f(a) + f(b)) / 2;
	double step;
	
	
	
	if (fabs(value1) < eps) {
		return n;
	}
	do {
		n *= 2;
		step = (b - a) / n;
		result = 0.0;
		double left = a, right = a + step;
		for (int j = 1; j <= n; j++) {
			result += (right - left) * (f(left) + f(right)) / 2;
			left += step;
			right += step;
		}
		if (fabs(result - value1) < eps) {
			break;
		}
		else {
			value1 = result;
		}
	} while (true);
	return n;

}



int main() {
	cout << "请输入a,精度:";
	double a, eps, result;
	cin >> a >> eps;
	double b[7] = { 3,0,10.65,0.25,10000,1,-1 };
	for (int j = 0; j < 7; j++) {
		integral_trapez(a, b[j], eps, result);
		int n = integral_trapez(a, b[j], eps, result);
		if (b[j] <= 0) {
			cout << "[1 ," << b[j] << "]" << "   积分值: 无解" << endl;
		}
		else if(a>b[j]) {
			cout << "[1 ," << b[j] << "]" << "   积分值: " << (-result) << "   分割数:" << integral_trapez(a, b[j], eps, result) << endl;
		}
		else {
			cout << "[1 ," << b[j] << "]" << "   积分值: " << result << "   分割数:" << integral_trapez(a, b[j], eps, result) << endl;
		}
	}
	return 0;
}