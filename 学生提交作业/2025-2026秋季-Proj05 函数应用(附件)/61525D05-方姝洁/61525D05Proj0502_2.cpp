//递归法
#include<iostream>
#include<iomanip>
using namespace std;

double height(double h,double r, int i) {
	if (i < 1) cout << "error";
	if (i == 1) return h * r;
	else return r*height(h, r, i - 1);
}

double total_x(double h, double r, int i) {
	if (i < 1) cout << "error";
	if (i == 1) return h;
	else {
		double x = -1 * h;
		double h_ = h;
		for (int j = 1; j <= i; ++j) {
			x = x + 2 * h_;
			h_ = h_ * r;
		}
		return x;
	}
}

int main() {
	double h, r;
	int i;
	cout << "依次输入h,r,i";
	cin >> h >> r >> i;
	cout << setw(10) << "次数" << setw(10) << "总路程" << setw(10) << "反弹高度" << endl;
	for (int j = 1; j <= i; ++j) {
		cout << setw(10) << j << setw(10) << total_x(h,r,j) << setw(10) << height(h,r,j) << endl;
	}
}

//重复使用上次循环中的h
//递推法更好，因为它对内存占用更少且代码简单