#include<iostream>
#include<cmath>
using namespace std;
double f(double a, double b, double c, double d, double x0) {
	return a * x0 * x0 * x0 + b * x0 * x0 + c * x0 + d;
}
//定义三次函数 

double F(double a, double b, double c, double d, double x1, double x2) {
	
	if (f(a, b, c, d, x1) * f(a, b, c, d, x2) >= 0) {
		return 11;
	}
	else {
		while (fabs(f(a, b, c, d, x1)) > 1e-6 && fabs(f(a, b, c, d, x2)) > 1e-6) {
			double mid = (x1 + x2) / 2;
			if (f(a, b, c, d, x1) * f(a, b, c, d, mid) < 0) {
				x2 = mid;
			}
			else {
				x1 = mid;
			}
		}
		if (fabs(f(a, b, c, d, x1)) <= fabs(f(a, b, c, d, x2))) return x1;
		else return x2;
	}
}
//迭代求值 
int main() {
	cout << "输入三次方程4个系数a,b,c,d:";
	double a, b, c, d;
	cin >> a >> b >> c >> d;
	for (double i = -10.0; i < 10.0; i++) {
		if(fabs(f(a, b, c, d, i)) < 1e-6){
			cout<<i<<"  ";
		}//判断端点 
		if (F(a, b, c, d, i, i + 1) != 11.0) {
			if (F(a, b, c, d, i, i + 1) != i && F(a, b, c, d, i, i + 1) != i + 1) {
				cout << F(a, b, c, d, i, i + 1) << "   ";
			}//非端点 
		}
	}
}
//（a）单独判断端点值，防止输出两遍
//采用了二分法 
