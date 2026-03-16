#include<iostream>
#include<iomanip>

using namespace std;

double high(double h, double r, int i) {

	double current_height = h;

	for (int j = 1; j <= i; ++j) {
		current_height *= r;
	}
	return current_height;
}

int main() {
	double h = 0;
	double r = 0;
	int n = 0;

	cout << "请输入小球初始高度、反弹率、反弹的次数：";
	cin >> h >> r >> n;

	cout << setw(4)<< "次数"<< setw(10)<<"总路程"<< setw(10)<<"反弹高度" << endl;

	double total_distance = 0;

	for (int i = 1; i <= n; i++) {

		if (i == 1) {
			total_distance = h;
		}
		else {
			total_distance += 2 * high(h,r,i);
		}

		cout <<  setw(4) << i << setw(10) << total_distance << setw(10) << high(h, r, i) << endl;

	}

	return 0;

}

//a)设计思想：从初始状态开始，通过循环逐步计算每一反弹的高度和总路程
//b)递推法更好，代码简洁，避免函数调用的栈开销