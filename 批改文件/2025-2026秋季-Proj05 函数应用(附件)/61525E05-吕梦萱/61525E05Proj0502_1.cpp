//用递推法求反弹高度
#include<iostream>
#include<iomanip>
using namespace std;

double high(double h, double r, int i) {
	int j;
	double allh = h, fanh = h;
	for (j = 1; j <= i; j++) {
		fanh = r * fanh;
		std::cout << '\t' << j << '\t' << allh << '\t' << fanh << endl;
		allh = allh + 2 * fanh;
	}
	return 0;
}
int main() {
	double h, r;
	int i;
	std::cout << "请依次输入小球初始高度、反弹率、反弹次数：" << endl;
	std::cin >> h >> r >> i;
	std::cout << '\t' << "次数" << '\t' << "总路程" << '\t' << "反弹高度" << endl;
	high(h, r, i);
	return 0;
}
