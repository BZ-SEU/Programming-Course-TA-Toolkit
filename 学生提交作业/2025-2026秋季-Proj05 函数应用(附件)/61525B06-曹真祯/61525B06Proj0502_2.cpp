#include<iostream>
#include<iomanip>

using namespace std;

double high(double h, double r, int i) {
	double current_height = 0;
	if (i == 1) {
		current_height = h * r;
	}
	else {
		current_height = high(h, r, i - 1) * r;
	}
	return current_height;
}

double distance(double h, double r, int i) {
	double total_distance = 0;
	if (i == 1) {
		total_distance = h;
	}
	else {
		total_distance = distance(h, r, i - 1) + 2 * high(h, r, i - 1);
	}
	return total_distance;
}

int main() {
	double h = 0, r = 0;
	int n = 0;

	cout << "请输入小球初始高度、反弹率、反弹的次数：";
	cin >> h >> r >> n;

	cout << setw(4) << "次数" << setw(10) << "总路程" << setw(10) << "反弹高度" << endl;

	for (int i = 1; i <= n; ++i) {
		cout << setw(4) << i << setw(10) << distance(h, r, i) << setw(10) << high(h, r, i) << endl;
	}
	return 0;
}

//设计思想：通过设置两个递归函数实现自我调用，从当前状态回溯到初始状态；通过循环打印结果