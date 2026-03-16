//算法思想：利用上一次的计算结果作为这一次计算的初始值，一步步迭代至最终结果。
#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	double h, p;
	int n;
	double sum = 0;
	cout << "请输入小球的初始高度，反弹率和反弹次数：";
	cin >> h >> p >> n;
	if (p < 0) {
		cout << "反弹率不能为负" << endl;
		return 0;
	}
	if (n <= 0) {
		cout << "反弹次数需要大于等于1次" << endl;
		return 0;
	}
	cout<<setw(12) << "次数"<<setw(12) << "总路程"<<setw(12) << "反弹高度" << endl;
	for (int i = 1; i <= n; i++) {
		if (i == 1) {
			sum = sum + h;
			h = h * p;
		}
		else {
			sum = sum + 2*h;
			h = h * p;
		}
		cout << setw(12) << i << setw(12) << sum << setw(12) << h << endl;
	}
}
//我认为递推算法的效果更好，因为首先递推算法的效率更高（相比于递归），同时递推的算法都是基于上一次的结果，这与我们正常理解小球反弹的方式相似。
//并且若反弹次数过多时，利用递归可能出现栈溢出问题，用递推就不会了。