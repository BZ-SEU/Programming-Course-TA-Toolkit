//弹弹弹
//递归版本
#include <iostream>

double high(double h, double r, int i);

int main() {
	using std::endl;
	using std::cout;
	double h, r;//h是初始高度
	int i;
	//输入部分
	while (true) {
		cout << "请输入初始高度h, 反弹率r, 反弹次数i: ";
		std::cin >> h >> r >> i;
		if (h <= 0 || r <= 0 || i <= 0) {
			cout << "异常输入!请重试!" << endl;
			continue;
		}
		else break;
	}
	//打印表头
	cout << "次数" << '\t' << "总路程" << '\t' << '\t' << "反弹高度" << endl;
	double s = h;//初始化路程s
	for (int j = 1; j <= i; j++) {
		double h1 = high(h, r, j);
		cout << j << '\t' << s << '\t' << '\t' << h1 << endl;
		s += 2 * h1;
	}
	return 0;
}

double high(double h, double r, int i) {
	double h1 = h * r;
	if (i >= 2) {
		h1 = high(h, r, i - 1) * r;
	}
	return h1;
}
/*
设计思想：主题思想没啥其实，就是high这个函数要不断调用他自己求上一次的h值，然后不断进行递推计算返回该次h
我更喜欢递推
*/