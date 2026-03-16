//计算反弹
//递推
#include <iostream>

double high(double h, double r, int i);

int main() {
	using std::cout;
	using std::cin;
	using std::endl;

	double h0, r, h1;//h0是初始高度,h1是未来递推用的 
	int i;
	//输入部分
	while (true) {
		cout << "请输入初始高度h0, 反弹率r, 反弹次数i: ";
		cin >> h0 >> r >> i;
		if (h0 <= 0 || r <= 0 || i <= 0) {
			cout << "异常输入!请重试!" << endl;
			continue;
		}
		else break;
	}
	//打印表头
	cout << "次数" << '\t' << "总路程" << '\t' << '\t' << "反弹高度" << endl;
	//循环输出
	double s = h0;//总路程初始化
	for (int j = 1; j <= i; j++) {
		h1 = high(h0, r, i);//该次反弹高度
		cout << j << '\t' << s << '\t' << '\t' << h1 << endl;
		s += 2 * h1;
		h0 = h1;//将该次高度赋给下一次初始h0,下落高度
	}
	return 0;
}

double high(double h, double r, int i) {
	double high = r * h;
	return high;
}
/*
设计思想：没啥思想其实，就是像数列一样挨项递推，以上一次结果为下一次初始值
我更喜欢递推,但是递归更好懂（不安全,不一定高效）
*/