//二分法求根
#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <algorithm>

double a, b, c, d;

//caculate fx
double fx(double x) {
	double result;
	result = a * x * x * x + b * x * x + c * x + d;
	return result;
}

int main() {
	using std::cout;
	using std::cin;
	using std::endl;
	using std::fabs;
	//input elements
	while (true) {
		cout << "Please enter a b c d of the formula(with spacebar): ";
		cin >> a >> b >> c >> d;
		if (a == 0) {
			cout << "Invalid Input! Please try again!" << endl;
			continue;
		}
		else {
			break;
		}
	}
	//preparation
	const double epsilon = 1e-6;
	const double limit = 10;
	std::vector<double> roots;
	//double left, right, mid, step;
	//find approximate range
	for (int i = -limit; i < limit && roots.size() != 3; i++) {
		double left = i;
		double right = i + 1;
		double f_left = fx(left), f_right = fx(right);
		if (fabs(f_left) < epsilon) {//if f_left is smaller than epsilon, regard it as a root
			roots.push_back(left);
			continue;
		}
		if (fabs(f_right) < epsilon) {
			roots.push_back(right);
			i++;//to skip the next loop,in case of repeating
			continue;
		}
		//if there is a root--caculate
		if (f_left * f_right < 0) {
			double l = left, r = right;
			double mid;
			while (fabs(r - l) > epsilon) {
				mid = (l + r) / 2;
				double f_mid = fx(mid);
				if (fabs(f_mid) < epsilon) {
					break;
				}
				else {
					if (fx(l) * f_mid < 0) {
						r = mid;
					}
					else {
						l = mid;
					}
				}
			}
			roots.push_back(mid);
		}
	}
	//check the right limit
	if (fabs(fx(limit)) < epsilon) {
		roots.push_back(limit);
	}
	std::sort(roots.begin(), roots.end());
	//yepee,all hail <algorithm>!
	if (roots.size() < 3) {
		cout << "Wrong Formula! Cant find 3 roots in given range: [" << -limit << "," << limit << "] !" << endl;
	}
	else {
		cout << "Formula: " << a << "x^3 + " << b << "x^2 + " << c << "x + " << d << " = 0" << endl;
		cout << "The Roots are(from small to large): " << roots[0] << '\t' << roots[1] << '\t' << roots[2] << endl;
	}
	return 0;
}
//正确性：判断最左边端点是否函数值为0，如果是，加入根数组，同时跳过该次检索;如果不是，再判断右端点是否为0，如果是，加入根数组，同时跳过该次及下一次搜索（防止下一次搜索时又当成左端点再记录一次）
//同时，考虑到题目条件：每个根之间绝对值大于一，所以在左右步长为1的时候，跳过下次循环是完全合理的。
//提高效率：除了上述跳过几次寻找循环外，我还采用了根的数量统计。
//当根数组roots的大小不为3时才进行循环搜索（循环条件之一），这样找齐三个根之后可以快速结束，不必再进行无用检索