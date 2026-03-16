//采用递推的方法来求反弹的高度
#include<iostream>
#include<iomanip>
using namespace std;
double high(double h, double r, int i);
int main() {
	double h = 0, r = 0;
	int i = 0;
	cout << "请输入小球的初始高度h，反弹率r，反弹的次数i:";
	cin >> h >> r >> i;
	double sum = h;
	cout << "次数" << setw(12) << "总路程" << setw(12) << "反弹高度" << endl;
	for (int j = 1; j <= i; j++) {
		cout << j << setw(12) << sum << setw(12) << high(h, r, j) << endl;
		sum += high(h, r, j) * 2;
	
	}
	return 0;

}
double high(double h, double r, int i) {
	double current = h;
	for (int k = 1; k <= i; k++) {
		current *= r;
	}
	return current;
}
//在递推中利用循环结构在上一次的current的基础上来*r得到反弹的高度
//采用递推的方法更好，逻辑更加清晰，调试更加方便，占用的资源也更加少