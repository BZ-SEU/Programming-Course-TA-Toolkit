#include<iostream>
#include<cmath>
#include<iomanip>
double f(double a, double b, double c, double d, double n) {
	return ((b + a * n) * n + c) * n + d;
}
int main() {
	using namespace std;
	cout << "输入一元三次方程的标准式系数a,b,c,d:" << endl;
	double a, b, c, d, x[3] = { -11,-11,-11 };
	int j = 0, k = -10;
	cin >> a >> b >> c >> d;
	k++;
	while (k <= 10 && j < 3) {//设定当前根的个数等于三时结束循环来提高效率
		double f1 = f(a, b, c, d, k);
		double f2 = f(a, b, c, d, k + 1);
		if (fabs(f1) < 1e-6)//判断是否为整数根，这样兼具判断跟是否在端点区间情况和寻找到根的顺序正确性
			{
			x[j] = k;
			j++;
		}
		else if (f1 * f2 < 0){
			//二分法求根
			double left = k, right = k + 1;
			double mid;
			for (int i = 0; i < 50; i++) {
				mid = (left + right) / 2;
				double f_mid = f(a, b, c, d, mid);

				if (fabs(f_mid) < 1e-6) {//判断根是否在迭代区间的端点
					break;
				}
				else if (f(a, b, c, d, left) * f_mid <= 0) {
					right = mid;
				}
				else {
					left = mid;
				}
			}
			x[j] = mid;
			j++;
		}
		k++;
	}
	
	cout << "方程的实根为：" << setw(10) << x[0] << setw(10) << x[1] << setw(10) << x[2];
}
