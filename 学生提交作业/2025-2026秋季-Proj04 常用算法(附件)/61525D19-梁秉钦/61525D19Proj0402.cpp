#include<iostream>
#include<iomanip>
#include<cmath>
using namespace std;
//自定义三次函数
double f(double a, double b, double c, double d, double i) {
	return a * i * i * i + b * i * i + c * i + d;
}
//自定义二分法函数
double binarysearchroot(double a,double b,double c,double d,double left, double right) {
	double mid;
	while (right - left > 1e-6) {
		mid = (right + left) / 2.0;
		if (f(a, b, c, d, mid) == 0) {
			return mid;
		}
		else if(f(a,b,c,d,left)*f(a,b,c,d,mid)<0){
			right = mid;
		}
		else {
			left = mid;
		}
	}
	return (left + right) / 2.0;
}
int main() {
	cout << "请输入三次函数的各项系数：";
	double a, b, c, d;
	cin >> a >> b >> c >> d;
	int found = 0;
	for (double i = -10.0; i <= 10.0&& found<3; i++) {
		if (f(a, b, c, d, i) == 0.0) {
			cout << fixed << setprecision(5) << i << ' ';
			found++;
		}
		else if (f(a, b, c, d, i) * f(a, b, c, d, i + 1) < 0.0) {
			double root = binarysearchroot(a, b, c, d, i, i + 1);
			cout << fixed << setprecision(5) << root <<' ';
			found++;
		}
	}
	return 0;
}
//(a)直接先带入端点判断，如果不满足再进一步执行后面的代码
//(b)可以用三次函数的极值点来判断(利用导数)，可以进一步缩小区间