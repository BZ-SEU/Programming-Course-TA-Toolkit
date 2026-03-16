//求解三次方程
#include<iostream>
#include<cmath>
using namespace std;

double a, b, c, d;//打函数实在太麻烦了所以还是定义全局变量了
double F(double x) {
	double f= a * x * x * x + b * x * x + c * x + d;
	return f;
}

double erfen(double x1, double x2) {
	do {
		double mid = 0.5 * (x1 + x2);
		if (F(x1) * F(mid) <= 0) {
			x2 = mid;
		}
		else if(F(x1)*F(mid)>0) {
			x1 = mid;
		}
	} while (fabs (x2 - x1) > 1e-6);
	return x1;//x1和x2相差不大（精度在小数点后五位好像还要继续往后算
			  //直到四舍五入后x1,x2相等，但是我没算）
}

int main() {
	cout << "请依次输入方程的系数a,b,c,d:"<<endl;
	cin >> a >> b >> c >> d;
	double delta,x0,x1,x2,x3,f0,f1,f2,f3;//导数有关参数
	double  X1, X2, X3;//三次方程的解
	delta = 4 * b * b - 12 * a * c;//导数为二次方程，求驻点
	if (delta <= 0) {
		cout << "无三个解";
	}
	else {
		x0 = -10;
		x1 = (-1 * sqrt(delta) - 2 * b) / 6 / a;
		x2 = ( sqrt(delta) - 2 * b) / 6 / a;
		x3 = 10;//范围为[-10,10]
		f0 = F(x0);
		f1 = F(x1);
		f2 = F(x2);
		f3 = F(x3);//计算驻点的函数值
		if (f0 == 0) {
			cout << x0 << '\t';
		}
		if (f0 * f1 < 0) {
			X1 = erfen(x0, x1);
			cout << X1 << '\t';
		}
		if (f1 == 0) {
			cout << x1 << '\t';
		}
		if (f1 * f2 < 0) {
			X2 = erfen(x1, x2);
			cout << X2 << '\t';
		}
		if (f2 == 0) {
			cout << x2 << '\t';
		}
		if (f2 * f3 < 0) {
			X3 = erfen(x2, x3);
			cout << X3<<'\t';
		}
		if (f3 == 0) {
			cout << x3;
		}//区间顺序排列避免排序
	}
}


//先不考虑在端点处的根的情况，先算开区间，然后再讨论端点处函数是否为0
//我先求导，则最多只要二分三个区间；二分法建立了函数，代码比较简便
//迭代法缩小区间长度