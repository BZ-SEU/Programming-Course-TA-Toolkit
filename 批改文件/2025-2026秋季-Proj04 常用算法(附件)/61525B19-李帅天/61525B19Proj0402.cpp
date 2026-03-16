#include<iostream>
#include<iomanip>
using namespace std;
double calculate(double a, double b, double c, double d, double i) {
	return  a * i * i * i + b * i * i + c * i + d;
}
double root(double a, double b, double c, double d, double left, double right) {
	double mid, cmid;
	while ((right - left) > 1e-8) {
		mid = (left + right) / 2;
		cmid = calculate(a, b, c, d, mid);
		if (fabs(cmid) < 1e-6)
			return mid;
		if (calculate(a, b, c, d, left) * cmid < 0)
			right = mid;
		else
			left = mid;
	}
	return (left + right) / 2;
}
int main() {
	double a, b, c, d;
	cout << "Enter a,b,c,d" << '\n';
	cin >> a >> b >> c >> d;
	int count = 0;
	for (double i = -10.0; i < 10; i++) {
		double left = i, right = i + 1, cleft = calculate(a, b, c, d, left), cright = calculate(a, b, c, d, right);
		if (fabs(cleft) < 1e-6) {
			cout << setw(10) << left;//A
			count++;
			continue;
		}
		if (cleft * cright < 0) {
			double res = root(a, b, c, d, left, right);
			cout << setw(10) << res;
			count++;
		}
		if (count == 3)
			break;
	}
}
//正确性：若方程的根在迭代区间的端点，则在A处将其作为根输出
//效率：当找到三个根后，不再继续进行循环