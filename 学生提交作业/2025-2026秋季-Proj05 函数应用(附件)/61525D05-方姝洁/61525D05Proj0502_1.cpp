//递推法
#include<iostream>
#include<iomanip>
using namespace std;

int main() {
	double h, r, x{ -100 };
	int i;
	cout << "依次输入h,r,i";
	cin >> h >> r >> i;
	cout << setw(10) << "次数" << setw(10) << "总路程" << setw(10) << "反弹高度" << endl;
	for (int j = 1; j <= i; ++j) {
		x = x + 2 * h;
		h = h * r;
		cout << setw(10) << j << setw(10) << x << setw(10) << h << endl;
	}
}

//将本次增长的加到上一次的结果上