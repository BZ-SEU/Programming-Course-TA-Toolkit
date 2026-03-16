#include<iostream>
using namespace std;

void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {//定义 Jacobi函数
	const double epsilon = 1e-6;//误差取1e-6
	double x1 = 0, x2 = 0, _x1 = 0, _x2 = 0;
	int count = 0;//引入count计数，限制迭代次数，防止迭代不收敛
	for (double error = 0; ;) {
		_x1 = (b1 - a11 * x1 - a12 * x2 + a11 * x1) / a11;
		_x2 = (b2 - a21 * x1 - a22 * x2 + a22 * x2) / a22;
		error = abs(_x1 - x1) > abs(_x2 - x1) ? abs(_x1 - x1) : abs(_x2 - x1);
		if (error < epsilon||count>=2000)//限制迭代次数，防止迭代不收敛
			break;
		x1 = _x1, x2 = _x2;
		count++;
	}
	cout << "x1= " << _x1 << "   x2= " << _x2 << endl;
}
int main() {
	double a11, a12, a21, a22, b1, b2;
	cout << "请按序输入二元一次方程组每个方程的系数和常数项：" << endl;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	if (!a11 || !a12 || !b1 || !a21 || !a22 || !b2) {//对错误输入进行检测
		cout << "error!  输入错误！";//对错误输入进行反馈
		return 0;
	}
	Jacobi(a11, a12, b1, a21, a22, b2);
	return 0;
}
/*若要利用方程解完成进一步的工作，可以用其他类型定义Jacobi函数，如double，
再利用return返回函数解，进行后续工作*/