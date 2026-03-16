#include <iostream>
using namespace std;

int main() {
	double h, r, i, s = 0;
	cout << "输入初始高度，反弹率，反弹次数：" << endl;
	cin >> h >> r >> i;
	cout << "次数\t" << "总路程\t" << "反弹高度\t" << endl;
	for (int j = 1; j <= i; j++) {
		if (j == 1)
			s = h;                  //递推就是用循环来依次计算每一次的结果
		else
			s = s + 2 * h;
		h = h * r;
		cout << j << "\t" << s << "\t" << h << "\t" << endl;
	}

	return 0;
}