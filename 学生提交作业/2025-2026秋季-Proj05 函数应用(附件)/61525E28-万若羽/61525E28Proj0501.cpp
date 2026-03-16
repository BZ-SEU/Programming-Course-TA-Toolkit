#include<iostream>;
#include<cmath>;
using namespace std;
void jacobi(double a11, double a12, double b1, double a21, double a22, double b2,double&x1,double&x2);
int main(){
	double a11, a12, b1, a21, a22, b2, x1, x2;
	cout << "请输入方程的系数：" << endl;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	if (a11 == 0 || a22 == 0) {
		cout << "您输入的数无意义" << endl;
		return 0;
	}       //保证输入的数有意义
    jacobi(a11,a12,b1,a21,a22,b2,x1,x2);
	cout << "x1=" << x1 << "  " << "x2=" << x2 << endl;
}
void jacobi(double a11, double a12, double b1, double a21, double a22, double b2,double&x1,double&x2){
	double E = 1e-6, error1 = 0, error2 = 0;
	double x11=0, x12, x21=0, x22;
	int ceiling = 100, i = 0;
	do {
		x12 = (b1  - a12 * x21) / a11;
		x22 = (b2 - a21 * x11) / a22;
		error1 = abs(x12 - x11);
		error2 = abs(x22 - x21);
		x11 = x12;
		x21 = x22;
		i++;
	} while ((error1>E||error2>E)&&i<=ceiling);//限制循环次数
	x1 = x12;
	x2 = x22;	
}