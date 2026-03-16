#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
const double eps = 1e-6;
const int MAX_CYCLE = 1000;
void New_Jacobi(double a11, double a12, double b1, double a21, double a22, double b2,double &x1,double &x2) {
	double t{ 0 }, m{ 0 }, error1{ 1 }, error2{ 1 }, cycle{ 0 };
	while (error1 > eps || error2 > eps&&cycle<=MAX_CYCLE) {
		if (a11 != 0 && a22 != 0) {
			t = x1;
			m = x2;
			x1 = (b1 - a12 * m) / a11;
			x2 = (b2 - a21 * t) / a22;
			error1 = fabs(x1 - t);
			error2 = fabs(x2 - m);
			cycle++;
		}
		else { break; cout << "无解"; }
	} 
	
}
int main() {
	double a11{ 0 }, a12{ 0 }, a21{ 0 }, a22{ 0 }, b1{ 0 }, b2{ 0 }, x1{ 0 }, x2{ 0 };
	cout << "请输入系数：";
	cin >> a11 >> a12 >> b1>>a21 >> a22 >>  b2;
	New_Jacobi(a11, a12, b1, a21, a22, b2,x1,x2);
	cout << "x1=" << x1 << setw(6) << "x2= " << x2;
}
/*
4)
a）改进方案：如上，把方程解加进函数里面。或者用递归，调用自身完美符合要求。
b）①设置最大循环次数防止其循环太多次②判断a11和a22不能为0否则不能运行。*/