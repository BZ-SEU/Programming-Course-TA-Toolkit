#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;

double F(double a, double b) {
	return (1 / a + 1 / b) * (b - a) / 2;
}
double integral_trapez(double a, double b, double eps, int& count) {
	double sum = 0.0;
	count = 1;
	for (int i = 1; i < 25; i++) {
		double c = sum;
		sum = 0.0;
		int k = pow(2, i);
		for (int j = 0; j < k; j ++) {
			sum += F((a * (k - j) + b * j) / k, (a * (k - j - 1) + b * (j + 1)) / k);
		}
		if (fabs(sum - c) < eps) {
			return sum;
			break;
		}
		count = count * 2;
	}
}
int main() {
	double a = 1, b[7] = { 3,0,10.65,0.25,10000,1,-1 };
	int count = 0;
	double eps = 1e-3;
	for (int m = 0; m < 7; m++) {
		if (b[m] <= 0) {
			cout << "无解" << endl;
		}
		else {
			cout << "[1," << b[m] << "]" << setw(20)
				<< "积分值：" <<integral_trapez(1, b[m], eps, count) <<setw(20)
				<< "分割数:" << count << endl;
		}
	}
}
//试了好久这个格式真的不会对齐
