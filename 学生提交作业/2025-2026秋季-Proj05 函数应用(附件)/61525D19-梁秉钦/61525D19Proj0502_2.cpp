#include<iostream>
#include<iomanip>
using namespace std;

void title() {
	cout << left << setw(10) << "次数" << left << setw(10) << "总路程" << left << setw(10) << "反弹高度" << endl;
}

double backhigh(double h, double r, int i) {
	if (i == 1) {
		return h * r;
	}
	else {
		return backhigh(h, r, i - 1) * r;
	}
}


int main() {
	cout << "请输入初始高度、反弹率、反弹次数:" << endl;
	double initialhigh, rate;
	int i;
	cin >> initialhigh >> rate >> i;
	double sum = initialhigh;
	title();
	for (int k = 1; k <= i; k++) {
		cout << left << setw(10) << k << left << setw(10) << sum << left << setw(10) << backhigh(initialhigh, rate, k) << endl;
		sum += 2 * backhigh(initialhigh, rate, k);
	}
	return 0;
}
//