#include<iostream>
#include<iomanip>
using namespace std;
int main() {
	cout << "请依次输入初始高度，反弹率，反弹次数：" << endl;
	double hight, rate, n,s;
	cin >> hight >> rate >> n;
	s = -1*hight;
	if (hight <= 0 || rate <= 0 || rate > 1 || n <= 0) {
		cout << "哥们你自己按你填的数据投投试试 (*￣︿￣)" << endl;
	}
	else{
		cout << setw(10) << "次数" << setw(10) << "总路程" << setw(12) << "反弹高度" << endl;
		for (int i = 1; i <= n; i++) {
			s = s + hight * 2;
			hight = hight * rate;
			cout << setw(10) << i << setw(10) << s << setw(12) << hight << endl;
		}
	}
}