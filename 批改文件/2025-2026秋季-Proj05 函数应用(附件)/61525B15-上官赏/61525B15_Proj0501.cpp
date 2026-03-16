//老师能不能下次作业早点发...周末想写也写不了 // 这个是王老师决定的呢，我争取跟她反应一下
//Jacobi迭代求根
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

const double epsilon{ 1e-6 };//误差epsilon
const double Maxtimer{ 1e6 };//最大尝试次数

void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2);

int main() {
	double a11, a12, a21, a22, b1, b2;
	//准备输入
	while (true) {
		cout << "请输入a11 a12 b1 a21 a22 b2: ";
		cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
		if (a11 - a21 == 0 && a12 - a22 == 0) {
			cout << "异常输入！两个相同方程，无法求解！" << endl;
			continue;//实际输入相同方程或者四个系数均为0
		}
		else {
			if ((a11 == 0 && a21 == 0) || (a12 == 0 && a22 == 0)) {
				cout << "异常输入！两个相同方程，无法求解！" << endl;
				continue;//实际输入x1或x2系数均为零
			}
			else break;//合法输入
		}

	}
	//开始计算
	Jacobi(a11, a12, b1, a21, a22, b2);
	//结束
	return 0;
}

void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {
	double error = 1;//误差
	double x1 = 0;
	double x2 = 0;
	int cnt = 0;//计算次数
	if (a11 == 0) {
		x2 = b1 / a12;
		x1 = (b2 - a22 * x2) / a21;
	}
	else if (a22 == 0) {
		x1 = b2 / a21;
		x2 = (b1 - a11 * x1) / a12;
	}
	else while (error >= epsilon && cnt < Maxtimer) {
		double temp_x1 = x1;//暂存上一次x1值
		double temp_x2 = x2;
		x1 = (b1 - a12 * temp_x2) / a11;
		x2 = (b2 - a21 * temp_x1) / a22;
		if (fabs(x2 - temp_x2) >= fabs(x1 - temp_x1)) {
			error = fabs(x2 - temp_x2);
		}
		else {
			error = fabs(x1 - temp_x1);
		}
		cnt += 1;
	}
	//输出
	if (cnt <= Maxtimer) {
		cout << "x1" << " = " << x1 << setw(4) << "x2" << " = " << x2 << endl;
	}
	else {
		cout << "没能在Maxtimer = " << Maxtimer << "内找到有效解x1，x2(也有可能是精度不足)" << endl;
	}
}
/*
a)
改进方案：可以使用文件输入输出，采取循环，每次读取文件中的一组方程进行求解，
并将结果输出至对应文件中。
b)
输入方面可以尝试鉴别非数字输入，但是我没做（
然后我做了判断输入方程是否合法
计算方面我采取了保险，设置Maxtimer作为最大循环数，防止无解。
同时针对部分系数为零的情况进行了特殊处理,防止输出inf,-nan(迭代公式无效)
*/
