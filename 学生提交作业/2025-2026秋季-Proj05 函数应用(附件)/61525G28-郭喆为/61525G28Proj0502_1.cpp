//递推法
#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
void road(double h0, double r, int num) {
	double h = h0*r;
	double s = h0;
	//先判断次数范围，次数为1时特殊，单独处理
	if (num >=1) {
		cout << " 次数" << setw(20) << "总路程" << setw(20) << "反弹高度" << endl;
		cout << "  1" << setw(20) << s << setw(20) << h << endl;
		for (int i = 2; i <= num; i++) {
			s = s + h * 2;                            //递推累加
			h = h * r;                               //递推求出第i次反弹高度
			cout <<setw(3)<< i << setw(20) << s << setw(20) << h << endl;
		}
	}
	else { cout << "次数必为正整数" << endl; }


}int main() {
	double h0, r;
	int num;
	cin >> h0 >> r >> num;
	road(h0, r, num);
	return 0;
}
/*
递推法由前一次的反弹高度推出下一次的反弹高度
累加每一次的反弹高度即可求出总路程
 */