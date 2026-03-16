#include <iostream>
using namespace std;
double high(double h, double r, int i);

int main() {
	double h, r, i;
	cout << "输入初始高度，反弹率，反弹次数：" << endl;
	cin >> h >> r >> i;
	cout << "次数\t" << "总路程\t" << "反弹高度\t" << endl;
	double l = h, s = 0;
	for (int count = 1; count <= i; count++) {
		if (count == 1)
			s = s + l;                  //第一次单独说明
		else 
			s = s + 2*l;
		l = high(h, r, count);        
		cout << count << "\t" << s << "\t" << l << "\t" << endl;
	}

	return 0;
}

double high(double h, double r, int i) {
	if (i == 1)
		return h * r;
	if (i > 1)
		return r*high(h, r, i - 1);              //第i次等于第i-1次乘以r
	if (i < 1)
		return -1;           //错误次数

}