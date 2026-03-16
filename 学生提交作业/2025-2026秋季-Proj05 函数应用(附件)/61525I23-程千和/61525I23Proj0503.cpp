#include <iostream>
using namespace std;
double f(double x) {
	return (double)1 / x;
}
int integral_trapez(double a, double b, double eps, double& result) {
	double Integral = 0, _Integral = 1;
	int n = 1;
	double h = 1;
	double FrontLimit = a, BackLimit = a;
	if (a<=0 || b<=0) {
		result = 0;
		return -1;
	}
	if (a == b) {
		result = 0;
		return 1;
	}
	while (abs(Integral - _Integral) > eps) {
		FrontLimit = a, BackLimit = a;
		Integral = _Integral;
		_Integral = 0;
		h = (b-a) / n;
		for (int i = 0; i < n; i++) {
			FrontLimit = BackLimit;
			BackLimit = FrontLimit + h;//Store the values of limits to cutdown the computation
			_Integral += (f(FrontLimit) + f(BackLimit)) * h / 2;
		}
		n *= 2;
	}
	result = _Integral;
	return n/2;
}
void ProcessAndOutput(double b) {
	double result,a=1;
	int DivisionNumber;
	DivisionNumber = integral_trapez(a, b, 1e-3, result);//using quoted parameter result to get the integral value
	if (DivisionNumber != -1)
		cout << "[1,\t"<<b<<"\t]\t积分值:" << result << "\t分割数 : " << DivisionNumber << endl;
	else
		cout << "输入区间有误，积分失败！" << endl;
}
int main() {
	double b[7] = { 3,0,10.65,0.25,10000,1,-1 };
	for (int i = 0; i < 7; i++) {
		ProcessAndOutput(b[i]);
	}
	return 0;
}