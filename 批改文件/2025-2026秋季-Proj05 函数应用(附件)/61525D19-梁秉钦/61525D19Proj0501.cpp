#include<iostream>
#include<iomanip>
#include<cmath> //包含cmath头文件以使用fabs函数！！
using namespace std;

void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {
	double x1=0.0, x2=0.0;
	double x1_,x2_;
	const double eps = 1e-6;
	const double counts = 100;
	double count = 0.0;
	do {
		x1_ = (b1 - a12 * x2) / a11;
		x2_ = (b2 - a21 * x1) / a22;
		if (fabs(x1_ - x1) < eps && fabs(x2_ - x2) < eps) {
			break;
		}
		x1 = x1_;
		x2 = x2_;
		count++;
		if (count > counts) {
			cout << "迭代异常！" << endl;
			return;
		}
	} while (true);
	cout << fixed << setprecision(2) << x1 << ' ' << x2;
}


int main() {
	cout << "请输入参数a11,a12,b1,a21,a22,b2:"<<endl;
	double a11, a12, b1, a21, a22, b2, x1, x2;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	Jacobi(a11,a12,b1,a21,a22,b2);

	return 0;
}
//(a)更换Jacobi函数类型，变成返回值的函数，比如double类型
//(b)设置迭代次数上限，避免迭代不收敛；检查系数矩阵是否为0，若为0则无唯一解；检查aii是否为0