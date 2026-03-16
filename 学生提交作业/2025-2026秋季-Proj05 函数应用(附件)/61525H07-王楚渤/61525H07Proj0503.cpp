#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
double f(double x) {
	return 1 / x;
}
int integral_trapez(double a, double b, double eps, double& result) {
	double  result_=result+100;//使其能进入第一个循环，后续该值用于记录前一个积分值，与eps比较决定是否跳出循环
	int i = 1;
	while (fabs(result - result_) > eps) {
		result_ = result;
		i*=2;
		result = 0;
		for (int k = 1;k <= i;k++) {
			result += (f(a + (k - 1) * (b - a) / i) + f(a + k * (b - a) / i)) / 2 * (b - a) / i;
		}
	}
	return i-1;
}
int main() {
	double a, b, eps=1e-3, result=0;
	cout << "请输入积分端点" << endl;
	cin >> a >> b;
	if (a == 0 || b == 0) {
		cout << '[' << setw(5) << a << ',' << setw(5) << b << ']' << setw(5) << "积分值：无解" << endl;
		return 1;
	}
	integral_trapez(a, b, eps,result);
	cout << '[' << setw(5) << a << ',' << setw(5) << b << ']' << setw(5) << "积分值:" << setw(5) << result << setw(5) << "分割数：" << setw(5) << integral_trapez(a, b, eps, result);
}//result采用引用类型是为了result值
//我没采用什么特殊方法提高效率，积分时或许可以在前两个梯形上加或减小三角形以减少计算机的运算量