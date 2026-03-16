#include<iostream>
#include<iomanip>
using namespace std;
double h(double hight, double rate, double n) {
	if (n == 1) {
		return hight * rate;
	}
	return h(hight, rate, n - 1)*rate;
}

int main() {
	cout << "请依次输入初始高度，反弹率，反弹次数：" << endl;
	double hight, rate, n, s;
	cin >> hight >> rate >> n;
	s =  -hight;
	if (hight <= 0 || rate <= 0 || rate > 1 || n <= 0) {
		cout << "哥们你自己按你填的数据投投试试 (*￣︿￣)" << endl;
	}
	else {
		cout << setw(10) << "次数" << setw(10) << "总路程" << setw(12) << "反弹高度" << endl;
		for (int i = 1; i <= n; i++) {
			s = s + h(hight,rate,i) * 2/rate;
			cout << setw(10) << i << setw(10) << s << setw(12) << h(hight, rate, i) << endl;
		}
	}
}
//递推就是直接一个for循环，递归就是加了一个函数，用函数来表示反弹高度
//还是递推好用啊，逻辑清晰，一步到位