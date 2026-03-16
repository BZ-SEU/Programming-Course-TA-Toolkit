#include<iostream>
#include<cmath>
using namespace std;
int main() {
	double a, b, c, d;
	double roots[3];
	int root_count;		
	cout << "请输入方程参数a,b,c,d:" << endl;
	cin >> a, b, c, d;			//？ 注意：不是“逗号”表达式，cin >> a >> b >> c >> d;
	//cin >> a >> b >> c >> d;
	for (int i = -10; i < 10 && root_count < 3; i++) { //？ root_count无初值
		double left = i;
		double right = i + 1;
		double f_left = a * left * left * left + b * left * left + c * left + d;
		if (fabs(f_left) < 1e-6) {
			roots[root_count] = left;
			root_count++;
			continue;
		}
		double f_right = a * right * right * right + b * right * right + c * right + d;
		if (f_left * f_right < 0) {
			double left_bound = left;
			double right_bound = right;
			double mid;
			for (int iter = 0; iter < 100; iter++) {
				mid = (left_bound + right_bound) / 2;
				double f_mid = a * mid * mid * mid + b * mid * mid + c * mid + d;
				if (fabs(f_mid) < 1e-6) {
					break;
				}double f_left_bound = a * left_bound * left_bound * left_bound + b * left_bound * left_bound + c * left_bound + d;
				if (f_left_bound * f_mid < 0) {
					right_bound = mid;
				}
				else {
					left_bound = mid;
				}
			}
			roots[root_count] = mid;
			root_count++;
		}
	}
	if (root_count < 3) {
		double f_10 = a * 10 * 10 * 10 + b * 10 * 10 + c * 10 + d;
		if (fabs(f_10) < 1e-6) {
			roots[root_count] = 10;
			root_count++;
		}
	}
	for (int i = 0; i < root_count; i++) {
		if (i > 0)		//? 条件错误：i>=0, 数组下标从0开始
			cout << roots[i];	//？ 输出数据间应分割开
	}
	cout << endl;
	return 0;
}
