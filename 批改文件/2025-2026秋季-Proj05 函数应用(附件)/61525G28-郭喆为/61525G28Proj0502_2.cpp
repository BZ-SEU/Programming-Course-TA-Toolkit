//递归法
#include<iostream>
#include<iomanip>
using namespace std;
double high(double h, double r, int i) {
	if (i == 1) {
		return h*r;//终止条件，防止栈溢出
	}
	else {
		return high(h, r, i - 1) * r;//自我调用，使用前一项的函数值
	}
}
int main() {
	double h, r;
	int i;
	cin >> h >> r >> i;
	double s = h;
	if (i >= 1) {
		cout << " 次数" << setw(20) << "总路程" << setw(20) << "反弹高度" << endl;
		cout << "  1" << setw(20) << s << setw(20) << h * r << endl;
		for (int j = 2; j <= i; j++) {
			s = s + high(h, r, j - 1) * 2;
			cout << setw(3) << j << setw(20) << s << setw(20) << high(h, r, j) << endl;
		}
	}else{ cout << "次数必为正整数" << endl; }
}/*
 递归法自我调用，由上向下存储每一次的反弹高度，再由下向上依次处理
 */
//递归法好，递归法逻辑清晰，表达式简洁，在无栈溢出风险的情况下递归更有优势