#include<iostream>
#include<iomanip>
using namespace std;

void title() {
	cout << left << setw(10) << "次数" << setw(10) << "总路程" << setw(10) << "反弹高度" << endl;
}


int main() {
	cout << "请输入初始高度、反弹率、反弹次数:" << endl;
	double h, r;
	int i;
	cin >> h >> r >> i;
	double sum = h;
	double backhigh = r * h;
	title();
	for (int k = 1; k <= i; k++) {
		cout << left << setw(10) << k << setw(10) <<sum << setw(10) << backhigh << endl;
		sum += 2 * backhigh;
		backhigh /= 2;
	}
	return 0;
}