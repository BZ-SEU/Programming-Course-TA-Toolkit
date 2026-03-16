//递推法
#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
double high(double h, double r, int&i) {
	int h0 = 0; //定义反弹高度，应该为double类型
	h0 = h * pow(r, i);
	return h0;
}
int main() {
	int i0;
	double h, r;
	cin >> h >> r>>i0;
	cout << "次数     总路程     反弹高度" << endl;
	double sum=100;//定义总路程
	for (int i = 1;i <= i0;i++) {
		cout << setw(3)<<i << "     " << setw(5) << sum << "     " << setw(5) << high(h, r, i)<<endl;
		sum += 2 * high(h, r, i);
	}
	return 0;
}